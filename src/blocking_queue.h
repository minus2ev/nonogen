#pragma once

#include <deque>
#include <mutex>
#include <condition_variable>
#include <optional>
#include <algorithm>

template<typename T>
class BlockingQueue {
public:
    BlockingQueue() = default;
    void push(T value) {
        std::lock_guard<std::mutex> lock(m_mutex);
        if (m_stopped) {
            return;
        }
        m_queue.push_back(std::move(value));
        m_cv.notify_one();
    }
    bool push_unique(T value) {
        std::lock_guard<std::mutex> lock(m_mutex);
        if (m_stopped || std::find(m_queue.cbegin(), m_queue.cend(), value) != m_queue.cend()) {
            return false;
        }
        m_queue.push_back(std::move(value));
        m_cv.notify_one();
        return true;
    }
    std::optional<T> pop() {
        std::unique_lock<std::mutex> lock(m_mutex);
        m_cv.wait(lock, [this] { return !m_queue.empty() || m_stopped; });
        if (m_stopped) {
            m_queue.clear();
        }
        if (m_queue.empty()) {
            return std::nullopt;
        }
        T value = std::move(m_queue.front());
        m_queue.pop_front();
        return value;
    }
    // allows waiting threads to unblock
    void terminate() {
        {
            std::lock_guard<std::mutex> lock(m_mutex);
            m_stopped = true;
        }
        m_cv.notify_all();
    }
    bool empty() {
        std::lock_guard<std::mutex> lock(m_mutex);
        return m_queue.empty();
    }
    bool contains(const T& value) {
        std::lock_guard<std::mutex> lock(m_mutex);
        return std::find(m_queue.cbegin(), m_queue.cend(), value) != m_queue.cend();
    }
private:
    std::mutex m_mutex;
    std::condition_variable m_cv;
    std::deque<T> m_queue;
    bool m_stopped = false;
};