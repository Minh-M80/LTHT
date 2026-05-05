#include<winsock2.h>
#include<iostream>
#include<thread>
#include<mutex>

using namespace std;

float minVal = 9999;
bool stop = false;

mutex mtx;

//Ham nhan du lieu
void receiveData(SOCKET client){
	while(true){
		float t;
		
		recv(client, (char*)&t, sizeof(float), 0);
		
		mtx.lock();
		
		if(t < minVal) minVal=t;
		
		cout<<"Nhan: " << t <<endl;
		
		cout<<"Min hien tai: " <<minVal <<endl;
		
		if(t >= 0.8 && t<= 0.82){
			stop = true;
			mtx.unlock();
			break;
		}
		
		mtx.unlock();
	}
}

int main(){
	WSADATA wsa;
	WSAStartup(MAKEWORD(2,2), &wsa);
	
	SOCKET server = socket(AF_INET, SOCK_STREAM,0);
	
	sockaddr_in addr;
	
	addr.sin_family = AF_INET;
	addr.sin_port = htons(5000);
	addr.sin_addr.s_addr = INADDR_ANY;
	
	bind(server, (sockaddr*)&addr, sizeof(addr));
	
	listen(server,1);
	
	cout<<"Server dang cho...\n";
	
	SOCKET client = accept(server,NULL,NULL);
	
	thread t(receiveData,client);
	t.join();
	
	closesocket(client);
	closesocket(server);
	WSACleanup();
}














