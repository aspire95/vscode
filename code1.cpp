// Implementation of Multithreading with OpenMP in C++

#include <bits/stdc++.h>
#include <omp.h>
using namespace std;

int main() {
    int n;

    cout << "Enter Number of threads: ";
    cin >> n;

    cout << "\n--- Sequential Execution ---" << endl;
    for (int i = 0; i < n; i++) {
        cout << "Hello World!, from thread: " << i << " (sequential)" << endl;
    }

    cout << "\n--- Parallel Execution ---" << endl;

    omp_set_num_threads(n);

    #pragma omp parallel
    {
        int tid = omp_get_thread_num();

        // Only one thread prints at a time
        #pragma omp critical
        {
            cout << "Hello World!, from thread: " << tid << " (parallel)" << endl;
        }
    }

    return 0;
}
