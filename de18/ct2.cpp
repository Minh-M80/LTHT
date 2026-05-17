#include <winsock2.h>
#include <iostream>
#include <thread>
#include <algorithm>

using namespace std;

bool stop = false;

// Hàm nhận
void receiveData(SOCKET client) {
    while (true) {
        int n;

        recv(client, (char*)&n, sizeof(int), 0);

        if (n < 3) {
            stop = true;
            break;
        }

        int arr[100];

        recv(client, (char*)arr, n * sizeof(int), 0);

        sort(arr, arr + n);

        cout << "3 so nho nhat: ";

        for (int i = 0; i < 3; i++) {
            cout << arr[i] << " ";
        }

        cout << endl;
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

    SOCKET client = accept(server, NULL, NULL);

    thread t(receiveData, client);

    t.join();

    closesocket(client);
    closesocket(server);

    WSACleanup();
}