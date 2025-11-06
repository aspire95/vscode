// Q2: Array Sum (Atomic vs Critical)
#include <bits/stdc++.h>
#include <omp.h>
using namespace std;

#define N 1000000  // Number of terms to sum

int main() {
    long long sum_atomic = 0;

    cout << "--- Sum with #pragma omp atomic ---" << endl;
    double start_atomic = omp_get_wtime();

    // Parallel summation using atomic synchronization
    #pragma omp parallel for
    for (int i = 1; i <= N; i++) {
        #pragma omp atomic
        sum_atomic += i;
    }

    double end_atomic = omp_get_wtime();
    cout << "Final sum: " << sum_atomic << endl;
    cout << "Time taken: " << (end_atomic - start_atomic) << " seconds" << endl;


    long long sum_critical = 0;

    cout << "\n--- Sum with #pragma omp critical ---" << endl;
    double start_critical = omp_get_wtime();

    // Parallel summation using critical section synchronization
    #pragma omp parallel for
    for (int i = 1; i <= N; i++) {
        #pragma omp critical
        sum_critical += i;
    }

    double end_critical = omp_get_wtime();
    cout << "Final sum: " << sum_critical << endl;
    cout << "Time taken: " << (end_critical - start_critical) << " seconds" << endl;

    return 0;
}
