#include <iostream>
#include <thread>
#include <windows.h>

using namespace std;

char c;
bool stop = false;

void timer1() {
    while (true) {
    	cout<<"nhap ki tu:";
        cin >> c;
		
        cout << "HEX: " << hex << (int)c << dec << endl;

        if (c == '*') {
            stop = true;
            break;
        }

        this_thread::sleep_for(chrono::milliseconds(15));
    }
}

void timer2() {
    while (true) {
        Beep(1000, 50); // beep chu?n

        if (stop) break;

        this_thread::sleep_for(chrono::milliseconds(7));
    }
}

int main() {
    thread t1(timer1);
    thread t2(timer2);

    t1.join();
    t2.join();

    return 0;
}