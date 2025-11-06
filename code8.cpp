// Q3: Private variable example
#include<bits/stdc++.h>
#include <omp.h>
using namespace std;

int main() {
    int Aryabhatta = 10;

    cout << "--- Multiplication with private 'Aryabhatta' ---" << endl;

    #pragma omp parallel firstprivate(Aryabhatta)
    {
        int tid = omp_get_thread_num();
        int result = tid * Aryabhatta;

        #pragma omp critical
        {
            cout << "Thread ID: " << tid 
                 << " | Aryabhatta: " << Aryabhatta 
                 << " | Result: " << result << endl;
        }
    }

    return 0;
}

