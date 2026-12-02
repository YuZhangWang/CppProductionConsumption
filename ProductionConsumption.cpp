/*
 * @author: YuZhangWang
 * @date: 2022-02-13 17:30:41
 * @link: https://yuzhang.wang/
 */

#include <atomic>
#include <chrono>
#include <condition_variable>
#include <deque>
#include <iostream>
#include <mutex>
#include <string>
#include <thread>
#include <vector>

namespace
{
constexpr std::size_t BufferCapacity = 10;
constexpr int ProducerCount = 3;
constexpr int ConsumerCount = 1;

class ProducerConsumerSystem
{
public:
    void Run()
    {
        std::vector<std::thread> Workers;
        Workers.reserve(ProducerCount + ConsumerCount);

        for (int ProducerIndex = 0; ProducerIndex < ProducerCount; ++ProducerIndex)
        {
            Workers.emplace_back(&ProducerConsumerSystem::ProducerWorker, this, ProducerIndex + 1);
        }
        for (int ConsumerIndex = 0; ConsumerIndex < ConsumerCount; ++ConsumerIndex)
        {
            Workers.emplace_back(&ProducerConsumerSystem::ConsumerWorker, this, ConsumerIndex + 1);
        }

        std::cout << "生产者与消费者正在运行，按回车结束。\n";
        std::string IgnoredLine;
        std::getline(std::cin, IgnoredLine);

        IsRunning.store(false);
        SpaceAvailable.notify_all();
        ProductsAvailable.notify_all();
        for (std::thread& Worker : Workers)
        {
            Worker.join();
        }
        std::cout << "所有线程均已安全结束。\n";
    }

private:
    void ProducerWorker(int ProducerId)
    {
        while (IsRunning.load())
        {
            ProduceOne(ProducerId);
            std::this_thread::sleep_for(std::chrono::milliseconds(500));
        }
    }

    void ConsumerWorker(int ConsumerId)
    {
        while (IsRunning.load())
        {
            ConsumeOne(ConsumerId);
            std::this_thread::sleep_for(std::chrono::milliseconds(700));
        }
    }

    void ProduceOne(int ProducerId)
    {
        std::unique_lock<std::mutex> Lock(BufferMutex);
        SpaceAvailable.wait(Lock,
                            [this]()
                            {
                                return !IsRunning.load() || Buffer.size() < BufferCapacity;
                            });
        if (!IsRunning.load())
        {
            return;
        }

        const int Product = ++NextProductIdentifier;
        Buffer.push_back(Product);
        ProductsAvailable.notify_one();

        std::lock_guard<std::mutex> OutputLock(OutputMutex);
        std::cout << "生产者 " << ProducerId << " 生产产品 " << Product << "。\n";
        PrintBufferStateLocked();
    }

    void ConsumeOne(int ConsumerId)
    {
        std::unique_lock<std::mutex> Lock(BufferMutex);
        ProductsAvailable.wait(Lock,
                               [this]()
                               {
                                   return !IsRunning.load() || !Buffer.empty();
                               });
        if (!IsRunning.load() && Buffer.empty())
        {
            return;
        }

        const int Product = Buffer.front();
        Buffer.pop_front();
        SpaceAvailable.notify_one();

        std::lock_guard<std::mutex> OutputLock(OutputMutex);
        std::cout << "消费者 " << ConsumerId << " 消费产品 " << Product << "。\n";
        PrintBufferStateLocked();
    }

    void PrintBufferStateLocked() const
    {
        std::cout << "缓冲区[" << Buffer.size() << "/" << BufferCapacity << "]：";
        if (Buffer.empty())
        {
            std::cout << "空";
        }
        else
        {
            for (const int Product : Buffer)
            {
                std::cout << Product << ' ';
            }
        }
        std::cout << "\n";
    }

    std::atomic<bool> IsRunning{true};
    std::mutex BufferMutex;
    std::mutex OutputMutex;
    std::condition_variable SpaceAvailable;
    std::condition_variable ProductsAvailable;
    std::deque<int> Buffer;
    int NextProductIdentifier = 0;
};
}  // namespace

int main()
{
    ProducerConsumerSystem System;
    System.Run();
    return 0;
}
