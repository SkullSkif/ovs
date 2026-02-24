#include <mpi.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(int argc, char **argv)
{
    int rank, size;
    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    int iterations = 10;
    size_t bytes_in_message = 1;
    if (argc == 3){
        iterations = atoi(argv[1]);
        bytes_in_message = atol(argv[2]);
    }

    if (size < 2) {
        if (rank == 0)
            printf("Need at least 2 processes\n");
        MPI_Finalize();
        return 1;
    }

    char processor_name[MPI_MAX_PROCESSOR_NAME];
    int name_len;
    MPI_Get_processor_name(processor_name, &name_len);
    
    char *all_names = NULL;
    if (rank == 0) {
        all_names = (char *)malloc(size * MPI_MAX_PROCESSOR_NAME);
    }
    
    MPI_Gather(processor_name, MPI_MAX_PROCESSOR_NAME, MPI_CHAR,
               all_names, MPI_MAX_PROCESSOR_NAME, MPI_CHAR, 0, MPI_COMM_WORLD);

    if (rank == 0) {
        int all_same_node = 1;
        for (int i = 1; i < size; i++) {
            if (strcmp(&all_names[0], &all_names[i * MPI_MAX_PROCESSOR_NAME]) != 0) {
                all_same_node = 0;
                break;
            }
        }
        
        if (!all_same_node) {
            printf("!!NODE DIFF!!\n");
        } else {
            printf("!!SAME NODE!! (%s)\n", processor_name);
        }
        printf("!!%d processes!!\n", size);
        printf("!!Message size: %zu bytes!!\n!!iterations: %d!!\n", bytes_in_message, iterations);
        free(all_names);
    }

    int send_partner = (rank + 1) % size;
    int recv_partner = (rank - 1 + size) % size;
    
    char *send_buf = (char *)malloc(bytes_in_message);
    char *recv_buf = (char *)malloc(bytes_in_message);
    if (!send_buf || !recv_buf) {
        if (rank == 0)
            fprintf(stderr, "Error: failed to allocate buffers\n");
        free(send_buf);
        free(recv_buf);
        MPI_Finalize();
        return 1;
    }
    
    for (size_t i = 0; i < bytes_in_message; i++) {
        send_buf[i] = (char)(rank + i);
    }

    MPI_Request reqs[2];

    MPI_Isend(send_buf, (int)bytes_in_message, MPI_BYTE, send_partner, 0, MPI_COMM_WORLD, &reqs[0]);
    MPI_Irecv(recv_buf, (int)bytes_in_message, MPI_BYTE, recv_partner, 0, MPI_COMM_WORLD, &reqs[1]);
    MPI_Waitall(2, reqs, MPI_STATUSES_IGNORE);
    
    MPI_Barrier(MPI_COMM_WORLD);

    double t_start = MPI_Wtime();
    for (int i = 0; i < iterations; i++) {
        MPI_Isend(send_buf, (int)bytes_in_message, MPI_BYTE, send_partner, 0, MPI_COMM_WORLD, &reqs[0]);
        MPI_Irecv(recv_buf, (int)bytes_in_message, MPI_BYTE, recv_partner, 0, MPI_COMM_WORLD, &reqs[1]);
        MPI_Waitall(2, reqs, MPI_STATUSES_IGNORE);
    }
    MPI_Barrier(MPI_COMM_WORLD);
    double t_end = MPI_Wtime();

    double t_total = t_end - t_start;
    double t_avg = t_total / (double)iterations;

    double *all_times = NULL;
    if (rank == 0) {
        all_times = (double *)malloc(size * sizeof(double));
    }
    
    MPI_Gather(&t_avg, 1, MPI_DOUBLE, all_times, 1, MPI_DOUBLE, 0, MPI_COMM_WORLD);

    if (rank == 0) {
        double sum = 0;
        for (int i = 0; i < size; i++) {
            sum += all_times[i];
        }
        double global_avg = sum / size;
        
        printf("%zu,%.9f\n", bytes_in_message, global_avg);
        
        fprintf(stderr, "!!Min time: %.10f s\n", all_times[0]);
        fprintf(stderr, "!!Max time: %.10f s\n", all_times[size-1]);
        
        free(all_times);
    }

    free(send_buf);
    free(recv_buf);
    MPI_Finalize();
    return 0;
}