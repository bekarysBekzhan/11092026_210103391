#include <iostream>
#include <vector>
#include <thread>
#include <chrono>
#include <cmath>
#include <iomanip>

using namespace std;

const long long ITERATIONS = 200000000LL;

void compute(long long start, long long end, double& result)
{
    double x = 0.5;

    for (long long i = start; i < end; ++i)
    {
        x = x * 1.000000001 + sin(x);

        if (x > 1000000.0)
            x *= 0.000001;
    }

    result = x;
}

double runBenchmark(int numThreads)
{
    vector<thread> threads;
    vector<double> results(numThreads);

    long long chunk = ITERATIONS / numThreads;

    auto startTime = chrono::high_resolution_clock::now();

    for (int i = 0; i < numThreads; ++i)
    {
        long long start = i * chunk;
        long long end = (i == numThreads - 1)
                      ? ITERATIONS
                      : start + chunk;

        threads.emplace_back(
            compute,
            start,
            end,
            ref(results[i])
        );
    }

    for (auto& t : threads)
        t.join();

    auto endTime = chrono::high_resolution_clock::now();

    chrono::duration<double> elapsed =
        endTime - startTime;

    return elapsed.count();
}

int main()
{
    vector<int> threadCounts = {1, 2, 4, 8, 16, 32};

    cout << fixed << setprecision(4);

    double T1 = 0.0;

    for (int n : threadCounts)
    {
        cout << "\nThreads: " << n << endl;

        double r1 = runBenchmark(n);
        double r2 = runBenchmark(n);
        double r3 = runBenchmark(n);

        double avg = (r1 + r2 + r3) / 3.0;

        if (n == 1)
            T1 = avg;

        double speedup = T1 / avg;
        double efficiency = speedup / n;

        cout << "Run 1: " << r1 << " s\n";
        cout << "Run 2: " << r2 << " s\n";
        cout << "Run 3: " << r3 << " s\n";
        cout << "Average: " << avg << " s\n";
        cout << "Speedup: " << speedup << "x\n";
        cout << "Efficiency: " << efficiency * 100.0 << "%\n";
    }

    return 0;
}