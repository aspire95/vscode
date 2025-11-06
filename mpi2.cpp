#include <bits/stdc++.h>
#include <mpi.h>
using namespace std;

int main(int argc, char **argv) {
    MPI_Init(&argc, &argv);

    int rank;
    int count = 1;
    int sendbuf = 100;
    int recvbuf;
    int tag = 0;
    MPI_Comm comm = MPI_COMM_WORLD;
    MPI_Status status;

    MPI_Comm_rank(comm, &rank);

    if (rank == 0) {
        sendbuf = 100;
        cout << "Process " << rank << ": Sending " << sendbuf << " to process 1" << endl;
        MPI_Send(&sendbuf, count, MPI_INT, 1, tag, comm);

        MPI_Recv(&recvbuf, count, MPI_INT, 1, tag, comm, &status);
        cout << "Process " << rank << ": Received " << recvbuf << " from process 1" << endl;
    } 
    else if (rank == 1) {
        MPI_Recv(&recvbuf, count, MPI_INT, 0, tag, comm, &status);
        cout << "Process " << rank << ": Received " << recvbuf << " from process 0" << endl;

        sendbuf = 200;
        cout << "Process " << rank << ": Sending " << sendbuf << " to process 0" << endl;
        MPI_Send(&sendbuf, count, MPI_INT, 0, tag, comm);
    }

    MPI_Finalize();
    return 0;
}


// Run: mpic++ mpi2.c -o a && mpirun -np 2 ./a
