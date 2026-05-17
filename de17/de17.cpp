#include <iostream>
#include <thread>
#include <mutex>
#include <chrono>
#include <cstdlib>
#include <ctime>
#include <windows.h>

using namespace std;

bool stop = false;

unsigned int minVal = UINT_MAX;

mutex mtx;

// Task1
void task1() {
    srand(time(NULL));

    while (true) {
        unsigned int x = rand();

        mtx.lock();

        if (x > 2021 && x < minVal)
            minVal = x;

        mtx.unlock();

        if (x % 22092021 == 0) {
            stop = true;
            break;
        }

        this_thread::sleep_for(chrono::milliseconds(5));
    }
}

// Task2
void task2() {
    while (!stop) {
        mtx.lock();

        cout << "Min > 2021: " << minVal << endl;

        Beep(750, 200);

        mtx.unlock();

        this_thread::sleep_for(chrono::seconds(1));
    }
}

int main() {
    thread t1(task1);
    thread t2(task2);

    t1.join();
    t2.join();
}