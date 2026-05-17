#include <iostream>
#include <fstream>
#include <thread>
#include <chrono>

using namespace std;

bool stop = false;

// Task1
void task1() {
    while (true) {
        string st;

        getline(cin, st);

        ofstream file("vidu.txt", ios::app);

        file << st << endl;

        file.close();

        if (st == "quit") {
            stop = true;
            break;
        }
    }
}

// Task2
void task2() {
    while (!stop) {
        ifstream file("vidu.txt");

        string line;

        int count = 0;

        while (getline(file, line)) {
            cout << line << endl;
            count++;
        }

        cout << "So dong: " << count << endl;

        file.close();

        this_thread::sleep_for(chrono::seconds(2));
    }
}

int main() {
    thread t1(task1);
    thread t2(task2);

    t1.join();
    t2.join();
}