// Q4: Ordered Loop Execution
#include <bits/stdc++.h>
#include <omp.h>
using namespace std;

int main() {
    cout << "--- Parallel for loop without ordered ---" << endl;
    #pragma omp parallel for
    for (int i = 1; i <= 20; i++) {
        cout << i << " ";
    }

    cout << "\n\n--- Parallel for loop with #pragma omp ordered ---" << endl;
    #pragma omp parallel for ordered
    for (int i = 1; i <= 20; i++) {
        #pragma omp ordered
        cout << i << " ";
    }
    cout << endl;
}

