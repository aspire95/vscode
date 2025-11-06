// Q1: Print family members with thread IDs
#include<bits/stdc++.h>
#include<omp.h>
using namespace std;

int main(){
    const char *family[] = {"Father", "Mother", "Sister", "Brother"};
    const int n = sizeof(family) / sizeof(family[0]);

    cout<<"----Family Memebers and Thread IDs----"<<endl;
    #pragma omp parallel for
    for(int i=0; i<n; i++){
        int tid = omp_get_thread_num();

        #pragma omp critical
        {
            cout<<"Thrad ID: "<<tid<<", Name: "<<family[i]<<endl;
        }
    }
    return 0;
}
