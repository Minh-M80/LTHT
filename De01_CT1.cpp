//#include <iostream>
//#include <fstream>
//#include <thread>
//#include <cstdlib>
//#include <ctime>
#include<bits/stdc++.h>

using namespace std;

void ghiFile() {
    while (true) {
        int x = rand(); // sinh s? ng?u nhiên

        if (x % 2021 == 0) {
            cout << "So chia het 2021, dung CT1\n";
            break;
        }

        // m? file ghi dè
        ofstream file("dulieu.dat", ios::binary);

        if (file.is_open()) {
            file.write((char*)&x, sizeof(int));
            file.close();
            cout << "Da ghi: " << x << endl;
        }

        this_thread::sleep_for(chrono::milliseconds(200));
    }
}

int main() {
    srand(time(NULL));

    thread t(ghiFile);
    t.join();

    return 0;
}