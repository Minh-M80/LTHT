#include <winsock2.h>
#include <iostream>
#include <thread>

using namespace std;

int maxVal = -1;

bool stop = false;

void receiveData(SOCKET client) {
    while (true) {
        int k;

        recv(client, (char*)&k, sizeof(int), 0);

        if (k > maxVal)
            maxVal = k;

        cout << "MAX HEX: " << hex << maxVal << dec << endl;

        if (k > 1042021) {
            stop = true;
            break;
        }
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