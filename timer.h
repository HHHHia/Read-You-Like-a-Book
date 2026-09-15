#pragma once // 防止头文件重复包含

#include <chrono> // 包含时间相关的头文件
#include <iostream>

namespace engine // 引擎命名空间 -- 防止 Function 命名冲突
{

    class Timer
    {
    public:
        Timer()
        {
            m_start = std::chrono::steady_clock::now();
        }

        // 归零并重新开始计时
        void Reset()
        {
            m_accumulated = 0.0;
            m_start = std::chrono::steady_clock::now();
            m_running = true;
        }

        // 暂停计时：冻结已累计的时间，可再次 Start 继续
        void Stop()
        {
            if (m_running)
            {
                m_accumulated += std::chrono::duration<double>(
                                     std::chrono::steady_clock::now() - m_start)
                                     .count();
                m_running = false;
            }
            else
            {
                std::cout << "Timer is not running, cannot stop." << std::endl;
                return;
            }
        }

        // 从暂停处继续计时
        void Start()
        {
            if (!m_running)
            {
                m_start = std::chrono::steady_clock::now();
                m_running = true;
            }
        }

        // 从开始到现在经过的秒数（暂停期间不再增长）
        double Elapsed() const
        {
            if (!m_running)
            {
                return m_accumulated;
            }
            const auto now = std::chrono::steady_clock::now();
            return m_accumulated + std::chrono::duration<double>(now - m_start).count();
        }

        // 当前是否在计时中
        bool IsRunning() const
        {
            return m_running;
        }

    private:
        std::chrono::steady_clock::time_point m_start;
        double m_accumulated = 0.0; // 已冻结的累计秒数
        bool m_running = true;      // 是否处于计时中
    };

} // namespace engine