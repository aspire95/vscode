// Q3: Barrier Synchronization
#include <bits/stdc++.h>
#include <omp.h>
using namespace std;

int main() {
    int num_threads = omp_get_max_threads();   
    vector<int> squares(num_threads);          

    #pragma omp parallel
    {
        int id = omp_get_thread_num();         
        squares[id] = id * id;                 


        #pragma omp barrier

        #pragma omp master
        {
            cout << "--- Barrier Synchronization ---" << endl;
            for (int i = 0; i < num_threads; i++) {
                cout << "Thread " << i << " squared: " << squares[i] << endl;
            }
        }
    }

    return 0;
}

