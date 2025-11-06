#include <bits/stdc++.h>
#include <mpi.h>
using namespace std;

int main(int argc, char* argv[]) {
    int rank, size;
    const int n = 10;
    int array[n];
    int local_sum = 0;
    int total_sum = 0;
    
    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);
    
    // Ensure exactly 2 processes
    if (size != 2) {
        if (rank == 0) {
            cout << "Error: This program requires exactly 2 processes." << endl;
        }
        MPI_Finalize();
        return 1;
    }
    
    if (rank == 0) {
        cout << "Process 0: Initializing array..." << endl;
        for (int i = 0; i < n; i++) {
            array[i] = i + 1;
        }
        
        for (int i = 0; i < n / 2; i++) {
            local_sum += array[i];
        }
        cout << "Process 0: Local sum (first half) = " << local_sum << endl;
        
        // Send second half to process 1
        MPI_Send(&array[n / 2], n / 2, MPI_INT, 1, 0, MPI_COMM_WORLD);
        
        // Receive partial sum from process 1
        int p1_sum;
        MPI_Recv(&p1_sum, 1, MPI_INT, 1, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
        
        total_sum = local_sum + p1_sum;
        cout << "Process 0: Total sum = " << total_sum << endl;
        
    } else {
        int recv_array[n / 2];
        
        // Receive second half of array
        MPI_Recv(recv_array, n / 2, MPI_INT, 0, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
        
        for (int i = 0; i < n / 2; i++) {
            local_sum += recv_array[i];
        }
        cout << "Process 1: Local sum (second half) = " << local_sum << endl;
        
        // Send local sum back to process 0
        MPI_Send(&local_sum, 1, MPI_INT, 0, 0, MPI_COMM_WORLD);
    }
    
    MPI_Finalize();
    return 0;
}

// Run:  mpic++ -o a mpi_4.c && mpirun -np 4 ./a