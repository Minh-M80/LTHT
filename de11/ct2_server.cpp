#include <winsock2.h>
#include <iostream>
#include <thread>
#include <mutex>
#include <chrono>

using namespace std;

bool stop = false;
mutex mtx;

// Hàm nhận dữ liệu
void receiveData(SOCKET client) {
    while (true) {
        int n;

        // nhận n
        recv(client, (char*)&n, sizeof(int), 0);

        if (n <= 0) {
            stop = true;
            break;
        }

        float arr[100];

        // nhận mảng
        recv(client, (char*)arr, n * sizeof(float), 0);

        mtx.lock();

        float sum = 0;

        cout << "Mang nhan duoc: ";

        for (int i = 0; i < n; i++) {
            cout << arr[i] << " ";
            sum += arr[i];
        }

        cout << endl;

        cout << "Trung binh cong: " << sum / n << endl;

        mtx.unlock();
    }
}

// timer giả lập
void timerTask() {
    while (!stop) {
        cout << "Server dang cho du lieu...\n";

        this_thread::sleep_for(chrono::seconds(2));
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

    cout << "Server dang cho ket noi...\n";

    SOCKET client = accept(server, NULL, NULL);

    thread t1(receiveData, client);
    thread t2(timerTask);

    t1.join();
    t2.join();

    closesocket(client);
    closesocket(server);

    WSACleanup();
}