#include <iostream>
#include <thread>
#include <chrono>
#include <ctime>

using namespace std;

char c;
bool stop = false;

// Timer1
void timer1() {
    while (true) {
        cin >> c;

        cout << "HEX: " << hex << (int)c << dec << endl;

        if (c == '!') {
            stop = true;
            break;
        }

        this_thread::sleep_for(chrono::milliseconds(7));
    }
}

// Timer2
void timer2() {
    while (!stop) {
        time_t now = time(0);

        cout << "Time: " << ctime(&now);

        this_thread::sleep_for(chrono::milliseconds(3));
    }
}

int main() {
    thread t1(timer1);
    thread t2(timer2);

    t1.join();
    t2.join();
}