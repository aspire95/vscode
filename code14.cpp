// Q9: Calculation of Pi using reduction
#include <bits/stdc++.h>
#include <omp.h>
using namespace std;

#define N 100000000  // Number of intervals for integration

int main() {
    double sum = 0.0, pi = 0.0;
    double step = 1.0 / N;

    cout << "--- Pi Calculation using OpenMP Reduction ---" << endl;
    double start_time = omp_get_wtime();

    // Parallel computation using reduction
    #pragma omp parallel for reduction(+:sum)
    for (long long i = 0; i < N; i++) {
        double x = (i + 0.5) * step;
        sum += 4.0 / (1.0 + x * x);  // Integrand for π/4 = ∫(1/(1+x²)) dx
    }

    pi = sum * step;  // Multiply by step size to approximate integral

    double end_time = omp_get_wtime();

    cout << fixed << setprecision(15);
    cout << "Pi value: " << pi << endl;
    cout << "Time taken: " << (end_time - start_time) << " seconds" << endl;

    return 0;
}
