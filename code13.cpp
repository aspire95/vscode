// Q8: Parallel sum with reduction
#include <bits/stdc++.h>
#include <omp.h>
using namespace std;

#define N 10000000

int main() {
    long long sum_serial = 0, sum_parallel = 0;

    cout << "--- Serial Summation ---" << endl;
    double start_serial = omp_get_wtime();

    // Serial summation (single thread)
    for (int i = 0; i < N; i++) {
        sum_serial += 1;
    }

    double end_serial = omp_get_wtime();
    cout << "Sum: " << sum_serial << endl;
    cout << "Time: " << (end_serial - start_serial) << " seconds" << endl;

    cout << "\n--- Parallel Summation with Reduction ---" << endl;
    double start_parallel = omp_get_wtime();

    // Parallel summation using reduction
    #pragma omp parallel for reduction(+:sum_parallel)
    for (int i = 0; i < N; i++) {
        sum_parallel += 1;
    }

    double end_parallel = omp_get_wtime();
    cout << "Sum: " << sum_parallel << endl;
    cout << "Time: " << (end_parallel - start_parallel) << " seconds" << endl;

    return 0;
}

