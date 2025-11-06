// Q5: Matrix multiplication with static and dynamic scheduling
#include <bits/stdc++.h>
#include <omp.h>
using namespace std;

#define N 512
int A[N][N], B[N][N], C[N][N];

void initialize_matrices() {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            A[i][j] = i + j;
            B[i][j] = i - j;
            C[i][j] = 0;
        }
    }
}

int main() {
    cout << fixed << setprecision(6);

    // ---------------- Serial Execution ----------------
    initialize_matrices();
    cout << "--- Serial Matrix Multiplication ---" << endl;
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

    // ---------------- Static Scheduling ----------------
    initialize_matrices();
    cout << "\n--- Parallel Matrix Multiplication (Static Scheduling) ---" << endl;
    double start_static = omp_get_wtime();

    #pragma omp parallel for schedule(static)
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            for (int k = 0; k < N; k++) {
                C[i][j] += A[i][k] * B[k][j];
            }
        }
    }

    double end_static = omp_get_wtime();
    cout << "Time taken: " << end_static - start_static << " seconds" << endl;

    // ---------------- Dynamic Scheduling ----------------
    initialize_matrices();
    cout << "\n--- Parallel Matrix Multiplication (Dynamic Scheduling) ---" << endl;
    double start_dynamic = omp_get_wtime();

    #pragma omp parallel for schedule(dynamic)
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            for (int k = 0; k < N; k++) {
                C[i][j] += A[i][k] * B[k][j];
            }
        }
    }

    double end_dynamic = omp_get_wtime();
    cout << "Time taken: " << end_dynamic - start_dynamic << " seconds" << endl;

    return 0;
}
