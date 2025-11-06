#include <bits/stdc++.h>
#include <omp.h>
using namespace std;

#define N 10000000

int main() {
    double *A = new double[N];
    double *B = new double[N];
    double result_serial = 0.0, result_parallel = 0.0;

    // Initialize vectors
    for (int i = 0; i < N; i++) {
        A[i] = i * 0.0001;
        B[i] = i * 0.0002;
    }

    cout << "--- Serial Heavy Computation ---" << endl;
    double start_serial = omp_get_wtime();
    for (int i = 0; i < N; i++) {
        result_serial += sin(A[i]) * cos(B[i]);
    }
    double end_serial = omp_get_wtime();
    cout << "Result: " << scientific << result_serial << endl;
    cout << "Time taken: " << (end_serial - start_serial) << " seconds" << endl;

    cout << "\n--- Parallel Heavy Computation ---" << endl;
    double start_parallel = omp_get_wtime();

    #pragma omp parallel for reduction(+:result_parallel)
    for (int i = 0; i < N; i++) {
        result_parallel += sin(A[i]) * cos(B[i]);
    }

    double end_parallel = omp_get_wtime();
    cout << "Result: " << scientific << result_parallel << endl;
    cout << "Time taken: " << (end_parallel - start_parallel) << " seconds" << endl;

    delete[] A;
    delete[] B;

    return 0;
}
