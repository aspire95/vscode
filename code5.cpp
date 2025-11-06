#include<bits/stdc++.h>
#include<omp.h>
using namespace std;
#define N 100000000

int main(){
    static int vec[N];
    const int scaler = 10;

    double start = omp_get_wtime();

    #pragma omp parallel for schedule(dynamic)
    for(int i=0; i<N; i++){
        vec[i] += scaler;   
    }
    
    double end = omp_get_wtime();
    cout<<"Dynamic Time: "<< (end - start) <<endl;

    // (optional) quick correctness check printed by master thread only
    #pragma omp parallel
    {
        #pragma omp single
        {
            long long sum = 0;
            for(int i=0; i<N; i++) sum += vec[i];
            cout<<"Sum after addition (check): "<<sum<<endl;
        }
    }
    return 0;
}