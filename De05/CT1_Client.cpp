#include <winsock2.h>
#include <iostream>
#include <cstdlib>
#include <ctime>
#include <windows.h>

using namespace std;

// Hàm sinh s? và g?i
void generateAndSend(SOCKET s) {
    while (true) {
        int k = rand() % 20000; // s? ng?u nhiên

        // g?i sang server
        send(s, (char*)&k, sizeof(int), 0);

        cout << "Gui: " << k << endl;

        // di?u ki?n d?ng
        if (k > 10000 && k % 2022 == 0) break;

        Sleep(200);
    }
}

int main() {
    srand(time(NULL));

    // kh?i t?o Winsock
    WSADATA wsa;
    WSAStartup(MAKEWORD(2,2), &wsa);

    // t?o socket
    SOCKET s = socket(AF_INET, SOCK_STREAM, 0);

    // c?u hình server
    sockaddr_in server;
    server.sin_family = AF_INET;
    server.sin_port = htons(5000);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    // k?t n?i
    connect(s, (sockaddr*)&server, sizeof(server));

    // g?i hàm
    generateAndSend(s);

    closesocket(s);
    WSACleanup();
}