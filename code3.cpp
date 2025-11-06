#include<bits/stdc++.h>
#include<omp.h>
using namespace std;

int main(){
    omp_set_num_threads(4);

    cout<<"Using #pragma omp parallel: "<<endl;
    #pragma omp parallel
    {
        for(int i=0; i<4; i++){
            int tid = omp_get_thread_num();
            #pragma omp critical
            {
            cout<<"Hello from thread "<< tid<<" i= "<<i<<endl;
            }
        }
    }

    cout<<"Using #pragma omp prallel for: "<<endl;
    #pragma omp parallel for
    for(int i=0; i<4; i++){
        int tid = omp_get_thread_num();
        #pragma omp critical
        {
        cout<<"Hello from thread "<<tid<<" i= "<<i<<endl;
        }
    }
    return 0;
}