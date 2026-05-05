#include <iostream>
#include <thread>
#include <mutex>
#include <algorithm>
#include <chrono>

class Data
{
public:
    int data1{}, data2{}, data3{};
    std::mutex mtx;
public:
    void Show()
    {
        std::cout << "data1 = " << data1 << " data2 = " << data2 << " data3 = " << data3 << std::endl;
    }
};

void swap_lock(Data& dataFirst, Data& dataSecond)
{
    if (&dataFirst == &dataSecond)
        return;

    std::lock(dataFirst.mtx, dataSecond.mtx);
    std::lock_guard<std::mutex> lk_first(dataFirst.mtx, std::adopt_lock);
    std::lock_guard<std::mutex> lk_second(dataSecond.mtx, std::adopt_lock);

    std::swap(dataFirst.data1, dataSecond.data1);
    std::swap(dataFirst.data2, dataSecond.data2);
    std::swap(dataFirst.data3, dataSecond.data3);
}

void swap_scoped(Data& dataFirst, Data& dataSecond)
{  
    if (&dataFirst == &dataSecond)
        return;

    std::scoped_lock lock(dataFirst.mtx, dataSecond.mtx);

    std::swap(dataFirst.data1, dataSecond.data1);
    std::swap(dataFirst.data2, dataSecond.data2);
    std::swap(dataFirst.data3, dataSecond.data3);
}

void swap_unique(Data& dataFirst, Data& dataSecond)
{
    if (&dataFirst == &dataSecond)
        return;

    std::lock(dataFirst.mtx, dataSecond.mtx);
    std::unique_lock<std::mutex> lk_first(dataFirst.mtx, std::adopt_lock);
    std::unique_lock<std::mutex> lk_second(dataSecond.mtx, std::adopt_lock);
    
    std::swap(dataFirst.data1, dataSecond.data1);
    std::swap(dataFirst.data2, dataSecond.data2);
    std::swap(dataFirst.data3, dataSecond.data3);

}

int main()
{
    Data obj1{ 2, 4, 6 };
    Data obj2{ 3, 5, 7 };
    obj1.Show();
    obj2.Show();
    std::cout << "-------------" << std::endl;
    
    std::thread t1(swap_unique, std::ref(obj1), std::ref(obj2));
    std::thread t2(swap_scoped, std::ref(obj1), std::ref(obj2));
    std::thread t3(swap_unique, std::ref(obj1), std::ref(obj2));

    std::this_thread::sleep_for(std::chrono::milliseconds(10));

    obj1.Show();
    obj2.Show();
    
    t1.join();
    t2.join();
    t3.join();

    return EXIT_SUCCESS;
}
