#include <iostream>
#include <fstream>
#include <thread>
#include <mutex>
#include <chrono>
#include <string>

using namespace std;

string content = "";
bool done = false;

mutex mtx;

// Thread1: d?c file
void thread1() {
    ifstream file("vd.txt");
    
    char c;
    while (file.get(c)) {
        mtx.lock();

        cout << "[HEX] " << hex << (int)c << dec << endl;
        content += c;

        mtx.unlock();
    }

    done = true;
}

// Thread2: hi?n th? d? li?u
void thread2() {
    while (!done) {
        mtx.lock();

        cout << "[DATA] " << content << endl;

        mtx.unlock();

        this_thread::sleep_for(chrono::milliseconds(500));
    }

    // in l?n cu?i
    mtx.lock();
    cout << "[FINAL DATA] " << content << endl;
    mtx.unlock();
}

int main() {
    thread t2(thread2); // ch?y tru?c theo d?
    thread t1(thread1);

    t1.join();
    t2.join();
}