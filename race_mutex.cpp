#include <iostream>
#include <thread>
#include <vector>
#include <chrono>
#include <mutex>

using namespace std;

const int NUM_THREADS = 10;
const int INCREMENTS = 1000000;

int counter = 0;
mutex mtx;

void incrementCounter() {
    for (int i = 0; i < INCREMENTS; ++i) {
        lock_guard<mutex> lock(mtx);
        counter++;
    }
}

int main() {
    for (int run = 1; run <= 10; ++run) {

        counter = 0;
        vector<thread> threads;

        auto start = chrono::high_resolution_clock::now();

        for (int i = 0; i < NUM_THREADS; ++i) {
            threads.emplace_back(incrementCounter);
        }

        for (auto& t : threads) {
            t.join();
        }

        auto end = chrono::high_resolution_clock::now();

        auto elapsed =
            chrono::duration_cast<chrono::milliseconds>(end - start).count();

        cout << "Run #" << run
             << " | Actual = " << counter
             << " | Time = " << elapsed << " ms\n";
    }

    return 0;
}