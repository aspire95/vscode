// Q4: Partial sum of 20 numbers using lastprivate
#include<bits/stdc++.h>
#include <omp.h>
using namespace std;

#define N 20

int main() {
    int final_sum = 0;

    cout << "--- Lastprivate Clause Example ---" << endl;

    #pragma omp parallel for lastprivate(final_sum)
    for (int i = 1; i <= N; i++) {
        final_sum += i;  // Each thread has its private copy of final_sum
    }

    cout << "Final sum: " << final_sum << endl;
    return 0;
}

