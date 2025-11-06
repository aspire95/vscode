// Problem Statement 1: Matrix Matrix Multiplication

#include <bits/stdc++.h>
#include <omp.h>
using namespace std;

#define N 1024

int main() {
    int **A, **B, **C;
    A = new int*[N];
    B = new int*[N];
    C = new int*[N];

    int *A_data = new int[N * N];
    int *B_data = new int[N * N];
    int *C_data = new int[N * N];

    for (int i = 0; i < N; i++) {
        A[i] = &A_data[i * N];
        B[i] = &B_data[i * N];
        C[i] = &C_data[i * N];
    }

    // Initialize matrices
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            A[i][j] = i + j;
            B[i][j] = i - j;
            C[i][j] = 0;
        }
    }

    cout << "--- Serial Matrix Multiplication (N=" << N << ") ---" << endl;
    double start_serial = omp_get_wtime();

    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            for (int k = 0; k < N; k++) {
                C[i][j] += A[i][k] * B[k][j];
            }
        }
    }

    double end_serial = omp_get_wtime();
    cout << "Time taken: " << end_serial - start_serial << " seconds" << endl;

    // Reset result matrix
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++)
            C[i][j] = 0;

    cout << "\n--- Parallel Matrix Multiplication (N=" << N << ") ---" << endl;
    double start_parallel = omp_get_wtime();

    #pragma omp parallel for collapse(2) private(i, j, k)
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            for (int k = 0; k < N; k++) {
                C[i][j] += A[i][k] * B[k][j];
            }
        }
    }

    double end_parallel = omp_get_wtime();
    cout << "Time taken: " << end_parallel - start_parallel << " seconds" << endl;

    // Free allocated memory
    delete[] A;
    delete[] B;
    delete[] C;
    delete[] A_data;
    delete[] B_data;
    delete[] C_data;

    return 0;
}
