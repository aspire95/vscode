#include <bits/stdc++.h>
#include <mpi.h>
using namespace std;

int main(int argc, char** argv) {
    MPI_Init(&argc, &argv);

    int rank, size;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);   // Get current process rank (ID)
    MPI_Comm_size(MPI_COMM_WORLD, &size);   // Get total number of processes

    cout << "Hello World! Process " << rank 
         << " out of " << size << " processes." << endl;

    MPI_Finalize();
    return 0;
}

// mpic++ mpi1.cpp -o mpi1
// mpirun -np 4 ./mpi1
