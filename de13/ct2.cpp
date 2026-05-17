#include <iostream>
#include <fstream>
#include <thread>
#include <chrono>

using namespace std;

bool stop = false;

void readFile() {
    int countA = 0;

    while (!stop) {
        ifstream file("vidu.txt");

        char c;

        while (file.get(c)) {
            cout << "HEX: " << hex << (int)c << dec << endl;

            if (c == 'A')
                countA++;

            if (c == '#') {
                stop = true;
                break;
            }
        }

        file.close();

        this_thread::sleep_for(chrono::seconds(1));
    }

    cout << "So ky tu A = " << countA << endl;
}

int main() {
    thread t(readFile);

    t.join();
}