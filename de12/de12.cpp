#include <iostream>
#include <thread>
#include <mutex>
#include <chrono>

using namespace std;

char C[100];
int n = 0;

bool stop = false;

mutex mtx;

// Task1
void task1() {
    while (true) {
        char c;

        cin >> c;

        mtx.lock();

        C[n++] = c;

        mtx.unlock();

        if (c == '!') {
            stop = true;
            break;
        }
    }
}

// Task2
void task2() {
    while (!stop) {
        mtx.lock();

        cout << "Buffer: ";

        for (int i = 0; i < n; i++) {
            cout << C[i] << " ";
        }

        cout << endl;

        mtx.unlock();

        this_thread::sleep_for(chrono::seconds(1));
    }
}

// Task3
void task3() {
    int countA = 0;

    for (int i = 0; i < n; i++) {
        if (C[i] == 'A')
            countA++;
    }

    cout << "So ky tu A = " << countA << endl;
}

int main() {
    thread t1(task1);
    thread t2(task2);

    t1.join();
    t2.join();

    // chạy đồng bộ sau task1
    task3();
}