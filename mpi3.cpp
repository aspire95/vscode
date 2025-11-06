#include <bits/stdc++.h>
#include <mpi.h>
using namespace std;

int main(int argc, char **argv) {
    MPI_Init(&argc, &argv);

    int rank, size;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    int send_data = rank; 
    int received_data;

    // Define neighbors in a circular ring
    int left_neighbor = (rank - 1 + size) % size;
    int right_neighbor = (rank + 1) % size;

    int tag = 0;

    // Even ranks send first, odd ranks receive first — prevents deadlock
    if (rank % 2 == 0) { 
        MPI_Send(&send_data, 1, MPI_INT, right_neighbor, tag, MPI_COMM_WORLD);
        MPI_Recv(&received_data, 1, MPI_INT, left_neighbor, tag, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
    } else { 
        MPI_Recv(&received_data, 1, MPI_INT, left_neighbor, tag, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
        MPI_Send(&send_data, 1, MPI_INT, right_neighbor, tag, MPI_COMM_WORLD);
    }

    cout << "Process " << rank << ": Sent " << send_data 
         << " to " << right_neighbor 
         << ", Received " << received_data 
         << " from " << left_neighbor << endl;

    MPI_Finalize();
    return 0;
}


// Run: mpic++ -o a mpi_3.c  && mpirun -np 4 ./a
