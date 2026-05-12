#include <iostream>
#include <thread>
#include <mutex>
#include <list>
#include <chrono>

using namespace std;

list<int> S;
bool stop = false;
mutex mtx;

// Task1: nh?p
void task1() {
    while (true) {
        int x;
        cin >> x;

        if (x == -1) {
            stop = true;
            break;
        }

        mtx.lock();
        S.push_back(x);
        mtx.unlock();
    }
}

// Task2: hi?n th?
void task2() {
    while (!stop) {
        mtx.lock();

        cout << "List: ";
        for (int x : S) cout << x << " ";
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