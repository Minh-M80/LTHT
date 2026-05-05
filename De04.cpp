#include<bits/stdc++.h>
#include <windows.h>
using namespace std;

int max1 = -1, max2 = -1;
bool stop = false;


void task1(){
	while(true){
		int x = rand() % 20000;
		cout<<"Sinh: " <<x <<endl;
	
	
	if(x > max1){
		max2 = max1;
		max1 = x;
	} else if(x > max2 && x != max1){
		max2 = x;
	}
	
	if(x > 10000 && x%2021 == 0){
		stop = true;
		break;
	}
	
	this_thread::sleep_for(chrono::milliseconds(100));
}
}
	void task2(){
		while(true){
			cout<<"Max1: "<<max1 << " | Max2: " <<max2 <<endl;
			Beep(1000, 50);
			
			if(stop) break;
			
			this_thread::sleep_for(chrono::milliseconds(300));
		}
	}
int main(){
	    srand(time(NULL));

    thread t1(task1);
    thread t2(task2);

    t1.join();
    t2.join();

    return 0;
}