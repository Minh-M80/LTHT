// #include <iostream>
// #include <thread>
// #include <mutex>
// #include <chrono>

// using namespace std;

// int A[100];
// int n = 0;
// bool stop = false;

// mutex mtx;

// // Task1: nh?p d? li?u
// void task1() {
//     while (true) {
//         int x;
//         cout << "Nhap: ";
//         cin >> x;

//         if (x < 0) {
//             stop = true;
//             break;
//         }

//         mtx.lock();
//         A[n++] = x;   // ghi d? li?u
//         mtx.unlock();
//     }
// }

// // Task2: hi?n th? + t�nh trung b�nh
// void task2() {
//     while (!stop) {
//         mtx.lock();

//         cout << "Mang: ";
//         int sum = 0;

//         for (int i = 0; i < n; i++) {
//             cout << A[i] << " ";
//             sum += A[i];
//         }

//         if (n > 0)
//             cout << " | TB: " << (float)sum / n;

//         cout << endl;

//         mtx.unlock();

//         this_thread::sleep_for(chrono::seconds(1));
//     }

//     // in l?n cu?i
//     mtx.lock();
//     cout << "FINAL Mang: ";
//     int sum = 0;
//     for (int i = 0; i < n; i++) {
//         cout << A[i] << " ";
//         sum += A[i];
//     }
//     if (n > 0)
//         cout << " | TB: " << (float)sum / n;
//     cout << endl;
//     mtx.unlock();
// }

// int main() {
//     thread t1(task1);
//     thread t2(task2);

//     t1.join();
//     t2.join();
// }

#include <iostream>
#include <thread>
#include <mutex>
#include <chrono>

using namespace std;

const int SIZE = 5;

int A[SIZE];

int head = 0;
int count1 = 0;

bool stop = false;

mutex mtx;

// Task1
void task1(){

    while(true){

        int x;

        cout << "Nhap so: ";
        cin >> x;

        if(x < 0){
            stop = true;
            break;
        }

        mtx.lock();

        // lưu vào bộ đệm vòng
        A[head] = x;

        head = (head + 1) % SIZE;

        if(count1 < SIZE)
            count1++;

        mtx.unlock();
    }
}

// Task2
void task2(){

    while(!stop){

        mtx.lock();

        cout << "Mang: ";

        int sum = 0;

        for(int i = 0; i < count1; i++){

            cout << A[i] << " ";

            sum += A[i];
        }

        if(count1 > 0){

            float avg = (float)sum / count1;

            cout << " | TBC = " << avg;
        }

        cout << endl;

        mtx.unlock();

        this_thread::sleep_for(chrono::seconds(1));
    }
}

int main(){

    thread t1(task1);

    thread t2(task2);

    t1.join();

    t2.join();

    return 0;
}