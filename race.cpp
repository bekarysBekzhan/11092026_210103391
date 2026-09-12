#include <iostream>
#include <thread>
#include <vector>
#include <chrono>

using namespace std;

const int NUM_THREADS = 10;
const int INCREMENTS = 1000000;

long long counter = 0;

void incrementCounter()
{
    for (int i = 0; i < INCREMENTS; ++i)
    {
        counter++;
    }
}

int main()
{
    for (int run = 1; run <= 10; ++run)
    {
        counter = 0;

        vector<thread> threads;

        auto start = chrono::high_resolution_clock::now();

        for (int i = 0; i < NUM_THREADS; ++i)
            threads.emplace_back(incrementCounter);

        for (auto& t : threads)
            t.join();

        auto end = chrono::high_resolution_clock::now();

        auto elapsed =
            chrono::duration_cast<chrono::milliseconds>(
                end - start
            ).count();

        long long error = 10000000LL - counter;

        cout << "Run #" << run
             << " | Actual = " << counter
             << " | Error = " << error
             << " | Time = " << elapsed << " ms\n";
    }
}