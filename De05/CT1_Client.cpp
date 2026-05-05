#include <iostream>
#include <winsock2.h>
#include <cstdlib>
#include <ctime>


using namespace std;

int main(){
	srand(time(NULL));
	
	WSADATA wsa;
	WSAStartup(MAKEWORD(2,2), &wsa);
	
	SOCKET s = socket(AF_INET, SOCK_STREAM, 0);
	
	sockaddr_in server;
	
	server.sin_family = AF_INET;
	server.sin_port = htons(5000);
	server.sin_addr.s_addr = inet_addr("127.0.0.1");
	
	connect(s, (sockaddr*)&server, sizeof(server));
	
	while(true){
		int k = rand() % 20000;
		
		send(s, (char*)&k,sizeof(int),0);
		
		cout<<"Gui: " << k <<endl;
		
		if(k > 10000 && k%2022 ==0) break;
		
		Sleep(200);
	}
	
	closesocket(s);
	WSACleanup();
}