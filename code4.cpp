#include<bits/stdc++.h>
#include<omp.h>
using namespace std;

#define N 100000

int main(){
    static int vec[N];
    const int scaler = 10;
    
    double start = omp_get_wtime();

    // This directive tells tells the openmp create a team of threads and distribute the iterations among them
    #pragma omp parallel for schedule(static)   //Distribute equal size of chunks of iterations to each thread
    for(int i=0; i<N; i++){
        vec[i] += scaler;   //touches unique index and no race condition
    }

    double end = omp_get_wtime();
    cout<<"Static time: "<<(end - start)<<endl;

    // (optional) quick correctness check printed by master thread only
    #pragma omp parallel
    {
        #pragma omp single
        {
            long long sum = 0;
            for(int i=0; i<N; ++i){
                sum += vec[i];
            }
            cout<<"The sum after addition: "<< sum <<endl;
        }
    }

    return 0;
}