#include<bits/stdc++.h>
#include <winsock2.h>
#include <ws2tcpip.h>
#include <windows.h>
#include <iostream>

using namespace std;


int main(){
	WSADATA wsa;
	WSAStartup(MAKEWORD(2,2),&wsa);
	
	SOCKET server, client;
	server = socket(AF_INET,SOCK_STREAM,0);
	
	sockaddr_in serverAddr;
	
	serverAddr.sin_family = AF_INET;
	serverAddr.sin_port = htons(5000);
	serverAddr.sin_addr.s_addr = INADDR_ANY;
	
	
	bind(server, (sockaddr*)&serverAddr, sizeof(serverAddr));
	
	listen(server, 1);
	
	cout<<"Server dang cho ket noi ...\n";
	
	client = accept(server,NULL,NULL);
	
	int k;
	int maxVal = -1;
	
	while(true){
		recv(client, (char*)&k, sizeof(int), 0);
		
		cout<< "Nhan: "<<k<<endl;
		
		if(k> maxVal) maxVal = k;
		
		if(k > 10000 && k% 2022 ==0){
			cout<<"Dung server\n";
			break;
		}
		
		cout<<"Max hien tai: "<<maxVal <<endl;
	}
	
	closesocket(client);
	closesocket(server);
	WSACleanup();
	
}