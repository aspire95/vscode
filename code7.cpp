// Q2: Sum of squares of thread IDs
#include<bits/stdc++.h>
#include<omp.h>
using namespace std;

int main(){
    int sum_squares = 0;
    cout<<"---Square of thread IDs---"<<endl;

    #pragma omp parallel 
    {
        int id = omp_get_thread_num();
        int square = id * id;

        #pragma omp critical
        {
            cout<<"Thread ID: "<<id<<", Square: "<<square<<endl;
        }
        #pragma omp atomic
        sum_squares += square;
    }
    cout<<"Final sum of Squares: "<<sum_squares<<endl;

    return 0;
}
