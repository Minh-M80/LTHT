#include <iostream>
#include <thread>
#include <mutex>
#include <queue>
#include <chrono>

using namespace std;

queue<char> Q;

bool stop = false;

mutex mtx;

// Task1
void task1() {
    while (true) {
        char c;

        cin >> c;

        mtx.lock();

        Q.push(c);

        mtx.unlock();

        if (c == '#') {
            stop = true;
            break;
        }
    }
}

// Task2
void task2() {
    while (!stop) {
        mtx.lock();

        queue<char> temp = Q;

        cout << "Queue: ";

        while (!temp.empty()) {
            cout << temp.front() << " ";
            temp.pop();
        }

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