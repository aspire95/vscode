// Q6: Parallel Series Print using Sections
#include <bits/stdc++.h>
#include <omp.h>
using namespace std;

int main() {
    cout << "--- Parallel Series Print ---" << endl;

    #pragma omp parallel sections
    {
        #pragma omp section
        {
            int tid = omp_get_thread_num();
            #pragma omp critical
            {
            cout << "Series of 2 by thread " << tid << ": "<<endl;
            for (int i = 1; i <= 10; i++) {
                cout << 2 * i << " ";
            }
            cout << endl;
            }
            
        }

        #pragma omp section
        {
            int tid = omp_get_thread_num();

            #pragma omp critical 
            {
            cout << "\nSeries of 4 by thread " << tid << ": "<<endl;
            for (int i = 1; i <= 10; i++) {
                cout << 4 * i << " ";
            }
            cout << endl;
            }
        }
    }

    return 0;
}
