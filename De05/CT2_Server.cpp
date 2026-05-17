#include <winsock2.h>
#include <iostream>
#include <thread>
#include <mutex>
#include <chrono>

using namespace std;

int maxVal = -1;
bool stop = false;
mutex mtx;

// H�m nh?n d? li?u (Task ch�nh)
void receiveData(SOCKET client) {
    while (true) {
        int k;

        recv(client, (char*)&k, sizeof(int), 0);

        mtx.lock();

        cout << "Nhan: " << k << endl;

        if (k > maxVal) maxVal = k;

        if (k > 10000 && k % 2022 == 0) {
            stop = true;
            mtx.unlock();
            break;
        }

        mtx.unlock();
    }
}

// H�m timer (hi?n th? max li�n t?c)
void timerTask() {
    while (!stop) {
        mtx.lock();

        cout << "Max hien tai: " << maxVal << endl;

        mtx.unlock();

        this_thread::sleep_for(chrono::milliseconds(500));
    }
}

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2,2), &wsa);

    SOCKET server = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_port = htons(5000);
    addr.sin_addr.s_addr = INADDR_ANY;

    bind(server, (sockaddr*)&addr, sizeof(addr));
    listen(server, 1);

    cout << "Server dang cho ket  noi...\n";

    SOCKET client = accept(server, NULL, NULL);

    // thread nh?n d? li?u
    thread t1(receiveData, client);

    // timer (thread th? 2)
    thread t2(timerTask);

    t1.join();
    t2.join();

    closesocket(client);
    closesocket(server);
    WSACleanup();
}