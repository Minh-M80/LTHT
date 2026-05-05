// De 02

#include<bits/stdc++.h>

using namespace std;
mutex mtx;
string st = "";
bool stop = false;

string trim(string s){
	while(!s.empty()  && s.front() == ' ') s.erase(0,1);
	while(!s.empty() && s.back() == ' ') s.pop_back();
	return s;
}


void task1() {
    while (true) {
        string input;
        getline(cin, input);

        input = trim(input);

        mtx.lock();
        st = input;
        mtx.unlock();

        if (st == "bye") {
            stop = true;
            break;
        }
    }
}

void task2() {
    while (true) {
        mtx.lock();
        cout << "st = [" << st << "]" << endl;
        mtx.unlock();

        if (stop) break;

        this_thread::sleep_for(chrono::milliseconds(500));
    }
}


int main(){
	thread t1(task1);
	thread t2(task2);
	
	t1.join();
	t2.join();
	return 0;
}