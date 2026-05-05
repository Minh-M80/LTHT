#include <winsock2.h>
#include <iostream>
#include <cstdlib>
#include <ctime>
#include <windows.h>

using namespace std;

int main() {
    // 1. Khởi tạo random
    srand(time(NULL));

    // 2. Khởi tạo Winsock
    WSADATA wsa;
    WSAStartup(MAKEWORD(2,2), &wsa);

    // 3. Tạo socket
    SOCKET s = socket(AF_INET, SOCK_STREAM, 0);

    // 4. Cấu hình server
    sockaddr_in server;
    server.sin_family = AF_INET;              // IPv4
    server.sin_port = htons(5000);            // port
    server.sin_addr.s_addr = inet_addr("127.0.0.1"); // localhost

    // 5. Kết nối
    connect(s, (sockaddr*)&server, sizeof(server));

    // 6. Gửi dữ liệu
    while (true) {
        float t = (float)rand() / RAND_MAX; // số thực 0→1

        send(s, (char*)&t, sizeof(float), 0);

        cout << "Gui: " << t << endl;

        if (t >= 0.8 && t <= 0.82) break;

        Sleep(200);
    }

    closesocket(s);
    WSACleanup();
}