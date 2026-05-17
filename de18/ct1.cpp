#include <winsock2.h>
#include <iostream>

using namespace std;

void inputAndSend(SOCKET s) {
    while (true) {
        int n;

        cout << "Nhap n: ";
        cin >> n;

        send(s, (char*)&n, sizeof(int), 0);

        if (n < 3) break;

        int arr[100];

        for (int i = 0; i < n; i++) {
            cin >> arr[i];
        }

        send(s, (char*)arr, n * sizeof(int), 0);
    }
}

int main() {
    WSADATA wsa;

    WSAStartup(MAKEWORD(2,2), &wsa);

    SOCKET s = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in server;

    server.sin_family = AF_INET;
    server.sin_port = htons(5000);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    connect(s, (sockaddr*)&server, sizeof(server));

    inputAndSend(s);

    closesocket(s);

    WSACleanup();
}