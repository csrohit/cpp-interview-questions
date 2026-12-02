#include <condition_variable>
#include <cstdio>
#include <mutex>
#include <thread>

constexpr int MAX_COUNT = 20;
int volatile counter    = 1;
std::mutex              m;
std::condition_variable cv;

void print_odd()
{
    while (true)
    {
        std::unique_lock<std::mutex> lock(m);

        cv.wait(lock, []() { return (((counter & 1) == 1) || counter > MAX_COUNT); });

        if (counter > MAX_COUNT)
        {
            cv.notify_one();
            break;
        }

        printf("Odd : %2d\n", counter++);
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
        cv.notify_one();
    }
}

void print_even()
{
    while (true)
    {
        std::unique_lock<std::mutex> lock(m);

        cv.wait(lock, []() { return (((counter & 1) == 0) || counter > MAX_COUNT); });

        if (counter > MAX_COUNT)
        {
            lock.unlock();
            cv.notify_one();
            break;
        }

        printf("Even: %2d\n", counter++);
        lock.unlock();
        cv.notify_one();
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }
}

int main()
{
    std::thread odd(print_odd);
    std::thread even(print_odd);

    if (odd.joinable())
    {
        odd.join();
    }

    if (even.joinable())
    {
        even.join();
    }
}
