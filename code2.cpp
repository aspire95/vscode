#include <bits/stdc++.h>
#include <omp.h>
using namespace std;

#define N 5

int main() {
    int a[N] = {1, 2, 3, 4, 5};
    int b[N] = {6, 7, 8, 9, 10};
    int c[N];

    omp_set_num_threads(4); // set number of threads

    cout << "Correct method with #pragma omp parallel for: (loop runs 5 times)\n";
    #pragma omp parallel for
    for (int i = 0; i < N; i++) {
        c[i] = a[i] + b[i];
        #pragma omp critical
        {
            cout << "Thread " << omp_get_thread_num()
                 << " processed index " << i
                 << ", result " << c[i] << endl;
        }
    }

    cout << "\nIncorrect method with #pragma omp parallel: (loop runs 5*4 times)\n";
    #pragma omp parallel
    {
        int tid = omp_get_thread_num();
        for (int i = 0; i < N; i++) {
            c[i] = a[i] + b[i];
             #pragma omp critical
            {
                cout << "Thread " << tid
                     << " processed index " << i
                     << ", result " << c[i] << endl;
            }
        }
    }

    return 0;
}
