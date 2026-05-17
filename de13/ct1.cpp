#include <iostream>
#include <fstream>
#include <thread>

using namespace std;

void writeFile() {
    while (true) {
        char c;

        cin >> c;

        ofstream file("vidu.txt", ios::app);

        file << c;

        file.close();

        if (c == '#') break;
    }
}

int main() {
    thread t(writeFile);

    t.join();
}