// De 01 CT2 read file

#include<bits/stdc++.h>
using namespace std;

void docFile(){
	while(true){
		ifstream file("dulieu.dat", ios::binary);
		
		if(file.is_open()){
			int x;
			file.read((char*)&x, sizeof(int));
			file.close();
			
			cout<<"Doc duoc: "<<x<<endl;
			
			if(x%2021==0){
				cout<<"Dung CT2\n";
				break;
			}
		}
		
		this_thread::sleep_for(chrono::milliseconds(200));
		
	}
}

int main(){
	thread t(docFile);
    t.join();
    return 0;
}
