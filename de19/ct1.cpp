#include <winsock2.h>
#include <iostream>
#include <cstdlib>
#include <ctime>

using namespace std;

void generateAndSend(SOCKET s) {
    srand(time(NULL));

    while (true) {
        int k = rand();

        send(s, (char*)&k, sizeof(int), 0);

        cout << "Gui: " << k << endl;

        if (k > 1042021) break;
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

    generateAndSend(s);

    closesocket(s);

    WSACleanup();
}