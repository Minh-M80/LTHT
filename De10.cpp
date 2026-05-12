#include <iostream>
#include <thread>
#include <mutex>
#include <windows.h>
#include <chrono>

using namespace std;

char A[100];
int n = 0;
bool stop = false;

mutex mtx;

// Task1: nhập ký tự
void task1() {
    while (true) {
        char c;
        cin >> c;

        if (c == '#') {
            stop = true;
            break;
        }

        mtx.lock();
        A[n++] = c;
        mtx.unlock();
    }
}

// Task2: hiển thị + RAM
void task2() {
    MEMORYSTATUSEX mem;
    mem.dwLength = sizeof(mem);

    while (!stop) {
        GlobalMemoryStatusEx(&mem);

        mtx.lock();

        cout << "Mang: ";
        for (int i = 0; i < n; i++) cout << A[i] << " ";

        cout << " | RAM free: " 
             << mem.ullAvailPhys / (1024 * 1024) << " MB";

        cout << endl;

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