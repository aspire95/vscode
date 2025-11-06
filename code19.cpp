// Q5: Family Members with Thread IDs in C
#include <bits/stdc++.h>
#include <omp.h>
using namespace std;

int main() {
    const char* family[] = {"Father", "Mother", "Brother", "Sister"};
    int n = sizeof(family) / sizeof(family[0]);

    cout << "--- Family Members and Thread IDs ---" << endl;

    #pragma omp parallel for
    for (int i = 0; i < n; i++) {
        cout << "Thread ID: " << omp_get_thread_num()
             << ", Name: " << family[i] << endl;
    }

    return 0;
}
