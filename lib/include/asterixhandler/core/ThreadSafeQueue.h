#ifndef THREADSAFEQUEUE_H
#define THREADSAFEQUEUE_H

#include <queue>
#include <mutex>
#include <condition_variable>
#include <chrono>
#include <optional>

/**
 * @brief A thread-safe queue for passing data between producer and consumer threads.
 *
 * Multiple producers can push() concurrently, and multiple consumers can pop().
 * Optionally bounded: if maxSize > 0, push() blocks when the queue is full.
 *
 * @tparam T  The element type stored in the queue
 */
template <typename T>
class ThreadSafeQueue
{
public:
    explicit ThreadSafeQueue(size_t maxSize = 0)
        : m_maxSize(maxSize)
    {
    }

    /**
     * @brief Push an item into the queue. Blocks if bounded and full.
     */
    void push(const T& item)
    {
        std::unique_lock<std::mutex> lock(m_mutex);
        if (m_maxSize > 0) {
            m_condFull.wait(lock, [this] { return m_queue.size() < m_maxSize; });
        }
        m_queue.push(item);
        m_condEmpty.notify_one();
    }

    /**
     * @brief Push an item (move semantics).
     */
    void push(T&& item)
    {
        std::unique_lock<std::mutex> lock(m_mutex);
        if (m_maxSize > 0) {
            m_condFull.wait(lock, [this] { return m_queue.size() < m_maxSize; });
        }
        m_queue.push(std::move(item));
        m_condEmpty.notify_one();
    }

    /**
     * @brief Pop an item, blocking until one is available or timeout expires.
     * @param item       Output: the popped item
     * @param timeoutMs  Maximum wait time in milliseconds (0 = wait forever)
     * @return true if an item was popped, false if timed out
     */
    bool pop(T& item, int timeoutMs = 0)
    {
        std::unique_lock<std::mutex> lock(m_mutex);
        if (timeoutMs > 0) {
            if (!m_condEmpty.wait_for(lock, std::chrono::milliseconds(timeoutMs),
                                      [this] { return !m_queue.empty(); })) {
                return false;
            }
        } else {
            m_condEmpty.wait(lock, [this] { return !m_queue.empty(); });
        }
        item = std::move(m_queue.front());
        m_queue.pop();
        if (m_maxSize > 0) {
            m_condFull.notify_one();
        }
        return true;
    }

    /**
     * @brief Try to pop without blocking.
     * @return The item if available, std::nullopt otherwise
     */
    std::optional<T> tryPop()
    {
        std::lock_guard<std::mutex> lock(m_mutex);
        if (m_queue.empty()) {
            return std::nullopt;
        }
        T item = std::move(m_queue.front());
        m_queue.pop();
        if (m_maxSize > 0) {
            m_condFull.notify_one();
        }
        return item;
    }

    /**
     * @brief Returns the current number of items in the queue.
     */
    size_t size() const
    {
        std::lock_guard<std::mutex> lock(m_mutex);
        return m_queue.size();
    }

    /**
     * @brief Returns true if the queue is empty.
     */
    bool empty() const
    {
        std::lock_guard<std::mutex> lock(m_mutex);
        return m_queue.empty();
    }

private:
    std::queue<T> m_queue;
    mutable std::mutex m_mutex;
    std::condition_variable m_condEmpty;  // signaled when item added
    std::condition_variable m_condFull;   // signaled when item removed (bounded mode)
    size_t m_maxSize;
};

#endif // THREADSAFEQUEUE_H
