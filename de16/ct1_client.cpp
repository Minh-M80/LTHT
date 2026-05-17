#include <winsock2.h>
#include <iostream>

using namespace std;

// Hàm nhập và gửi
void inputAndSend(SOCKET s) {
    while (true) {
        int n;

        cout << "Nhap n: ";
        cin >> n;

        // gửi n
        send(s, (char*)&n, sizeof(int), 0);

        if (n <= 0) break;

        int arr[100];

        for (int i = 0; i < n; i++) {
            cout << "arr[" << i << "] = ";
            cin >> arr[i];
        }

        // đảo ngược trước khi gửi
        int rev[100];

        for (int i = 0; i < n; i++) {
            rev[i] = arr[n - 1 - i];
        }

        // gửi mảng đảo
        send(s, (char*)rev, n * sizeof(int), 0);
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