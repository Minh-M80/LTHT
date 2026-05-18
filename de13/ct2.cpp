#include <iostream>
#include <fstream>
#include <thread>
#include <chrono>

using namespace std;

bool stop = false;

void readFile() {
    int countA = 0;

    int pos = 0;
        
    while (!stop) {
        ifstream file("vidu.txt");
        
        file.seekg(pos); // di chuyen con tro den vi tri cuoi cung da doc
        char c;

        while (file.get(c)) {
            cout << "HEX: " << hex << (int)c << dec << endl;

            if (c == 'A')
                countA++;
            
                pos++;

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