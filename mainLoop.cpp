#include <iostream>
#include <chrono>
#include <thread> //多线程包, 让多条代码可以同时运行

#include "timer.h"

int main()
{
    engine::Timer timer;

    const double totalTime = 20.0;
    const double interval = 5.0;
    double nextPrint = interval;
    bool pausedOnce = false;

    std::cout << "now the timer is running" << std::endl;

    while (true)
    {
        const double elapsed = timer.Elapsed();

        if (elapsed >= nextPrint)
        {
            std::cout << "hello (" << elapsed << "s)" << std::endl;
            nextPrint += interval;
        }

        if (elapsed >= totalTime)
        {
            break;
        }
        // 测试暂停功能：用标志位保证只暂停一次
        if (!pausedOnce && elapsed >= 10.0)
        {
            pausedOnce = true;
            std::cout << "stop timer, now is " << elapsed << "s" << std::endl;
            timer.Stop();

            // 主线程休眠3秒, 模拟暂停期间
            std::this_thread::sleep_for(std::chrono::seconds(3));

            std::cout << "start timer, now is " << elapsed + 3 << "s" << std::endl;
            timer.Start();
        }

        std::this_thread::sleep_for(std::chrono::milliseconds(20));
    }

    std::cout << "total: " << timer.Elapsed() << "s" << std::endl;

    system("pause");

    return 0;
}
