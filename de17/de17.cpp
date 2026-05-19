


#include <iostream>
#include <thread>
#include <mutex>
#include <chrono>
#include <cstdlib>
#include <ctime>
#include <windows.h>

using namespace std;

bool stop = false;

// lưu số nhỏ nhất > 2021
unsigned int minVal = UINT_MAX;

mutex mtx;

// Hàm sinh số 32-bit
unsigned int random32Bit() {

    // rand() đầu dịch trái 16 bit
    // rồi OR với rand() thứ 2
    return (rand() << 16) | rand();
}

// Task1
void task1() {

    while (true) {

        unsigned int x = random32Bit();

        mtx.lock();

        // tìm min > 2021
        if (x > 2021 && x < minVal) {
            minVal = x;
        }

        mtx.unlock();
        mtx.lock();
        cout << "Sinh: " << x << endl;
        mtx.unlock();
        // điều kiện dừng
        if (x % 22092021 == 0) {
            stop = true;
            break;
        }

        this_thread::sleep_for(
            chrono::milliseconds(2)
        );
    }
}

// Task2
void task2() {

    while (!stop) {

        mtx.lock();

        if (minVal != UINT_MAX) {

            cout << "Min > 2021: "
                 << minVal << endl;

            Beep(750, 200);
        }

        mtx.unlock();

        this_thread::sleep_for(
            chrono::seconds(10)
        );
    }
}

int main() {

    srand(time(NULL));

    thread t1(task1);
    thread t2(task2);

    t1.join();
    t2.join();

    return 0;
}