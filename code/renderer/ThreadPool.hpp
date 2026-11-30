#ifndef THREAD_POOL_HPP
#define THREAD_POOL_HPP

#include <vector>
#include <thread>
#include <functional>
#include <mutex>
#include <condition_variable>
#include <atomic>
#include <algorithm>

class ThreadPool
{
private:
    std::vector<std::thread> m_workers;
    std::mutex m_mutex;
    std::condition_variable m_cvStart;
    std::condition_variable m_cvDone;

    std::function<void(int)> m_currentTask;
    std::atomic<int> m_nextTaskIdx{0};
    int m_totalTasks{0};
    int m_activeWorkers{0};
    uint64_t m_generation{0};
    bool m_stop{false};

public:
    explicit ThreadPool(unsigned int numThreads = std::thread::hardware_concurrency())
    {
        unsigned int count = std::max(1u, numThreads);
        m_workers.reserve(count);

        for (unsigned int i = 0; i < count; ++i)
            m_workers.emplace_back(&ThreadPool::workerLoop, this);
    }

    ~ThreadPool()
    {
        {
            std::unique_lock<std::mutex> lock(m_mutex);
            m_stop = true;
        }
        m_cvStart.notify_all();

        for (auto& worker : m_workers)
        {
            if (worker.joinable())
            {
                worker.join();
            }
        }
    }

    void parallelFor(int numTasks, const std::function<void(int)>& task)
    {
        if (numTasks <= 0)
        {
            return;
        }

        if (m_workers.size() <= 1)
        {
            for (int i = 0; i < numTasks; ++i)
            {
                task(i);
            }
            return;
        }

        {
            std::unique_lock<std::mutex> lock(m_mutex);
            m_currentTask = task;
            m_nextTaskIdx.store(0, std::memory_order_relaxed);
            m_totalTasks = numTasks;
            m_activeWorkers = static_cast<int>(m_workers.size());
            ++m_generation;
        }

        m_cvStart.notify_all();

        {
            std::unique_lock<std::mutex> lock(m_mutex);
            m_cvDone.wait(lock, [this]()
            {
                return m_activeWorkers == 0;
            });
        }
    }

private:
    void workerLoop()
    {
        uint64_t localGen = 0;

        while (true)
        {
            {
                std::unique_lock<std::mutex> lock(m_mutex);
                m_cvStart.wait(lock, [this, localGen]()
                {
                    return m_stop || m_generation > localGen;
                });

                if (m_stop)
                {
                    return;
                }
                localGen = m_generation;
            }

            while (true)
            {
                int taskIdx = m_nextTaskIdx.fetch_add(1, std::memory_order_relaxed);
                if (taskIdx >= m_totalTasks)
                {
                    break;
                }
                m_currentTask(taskIdx);
            }

            {
                std::unique_lock<std::mutex> lock(m_mutex);
                --m_activeWorkers;
                if (m_activeWorkers == 0)
                {
                    m_cvDone.notify_one();
                }
            }
        }
    }
};

#endif