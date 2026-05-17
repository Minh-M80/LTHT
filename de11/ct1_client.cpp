#include <winsock2.h>
#include <iostream>

using namespace std;

// Hàm nhập mảng và gửi
void inputAndSend(SOCKET s) {
    while (true) {
        int n;

        cout << "Nhap n: ";
        cin >> n;

        // gửi n trước
        send(s, (char*)&n, sizeof(int), 0);

        if (n <= 0) break;

        float arr[100];

        // nhập mảng
        for (int i = 0; i < n; i++) {
            cout << "arr[" << i << "] = ";
            cin >> arr[i];
        }

        // gửi mảng
        send(s, (char*)arr, n * sizeof(float), 0);
    }
}

int main() {
    // khởi tạo Winsock
    WSADATA wsa;
    WSAStartup(MAKEWORD(2,2), &wsa);

    // tạo socket
    SOCKET s = socket(AF_INET, SOCK_STREAM, 0);

    // cấu hình server
    sockaddr_in server;
    server.sin_family = AF_INET;
    server.sin_port = htons(5000);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    // kết nối
    connect(s, (sockaddr*)&server, sizeof(server));

    inputAndSend(s);

    closesocket(s);
    WSACleanup();
}