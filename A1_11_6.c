/*
============================================================================

Team Member 1 Name        : Chirantan Biswas
Team Member 1 Roll No     : 302411001002
Team Member 2 Name        : Gunjan Basak
Team Member 2 Roll No     : 302411001001
Team Member 3 Name        : Avijit Goswami
Team Member 3 Roll No     : 302411001005

Assignment  : 6 - Parallel Matrix Multiplication using Threads
File Name   : A1_11_6.c
Input       : <matrix_size> <num_threads> <mod_value> <print_switch>
Output      : (optional) Matrices and multiplication result, timing info

Compilation (Example) : gcc -Wall -Wextra -pthread -o A1_11_6 A1_11_6.c
Execution (Example)   : ./A1_11_6 3000 4 100 0

Thread Listing  : ps -eLf | grep A1_11_6
CPU Utilization : sar -u 1 10  OR  cpustat -p $(pidof A1_11_6) 1

Output after running the program with one or more threads:

Elapsed Time (Matrix_dimension=3000, threads=1, mod_value=100, print_switch=0):
Start     : 1757572672.544866
End time  : 1757572737.334772
Matrix multiplication time (seconds): 64.789906

Thread Listing (1 worker thread + 1 main thread) : After running ps -eLf | grep run

adminpc     9728    4618    9728  2    2 12:07 pts/0    00:00:00 ./run 3000 1 100 0   # main process
adminpc     9728    4618    9729 95    2 12:07 pts/0    00:00:02 ./run 3000 1 100 0   # thread 1

--------------------------------------------------------------------------------

Elapsed Time (Matrix_dimension=3000, threads=2, mod_value=100, print_switch=0):
Start time: 1757572617.609171
End time  : 1757572652.204519
Matrix multiplication time (seconds): 34.595348

Thread Listing (2 worker threads + 1 main thread) : After running ps -eLf | grep run

adminpc     9706    4618    9706  1    3 12:06 pts/0    00:00:00 ./run 3000 2 100 0   # main process
adminpc     9706    4618    9707 99    3 12:06 pts/0    00:00:04 ./run 3000 2 100 0   # thread 1
adminpc     9706    4618    9708 99    3 12:06 pts/0    00:00:04 ./run 3000 2 100 0   # thread 2

--------------------------------------------------------------------------------

Elapsed Time (Matrix_dimension=3000, threads=3, mod_value=100, print_switch=0):
Start time: 1757572516.666722
End time  : 1757572541.106241
Matrix multiplication time (seconds): 24.439519

Thread Listing (3 worker threads + 1 main thread) : After running ps -eLf | grep run

adminpc     9576    4618    9576  2    4 12:05 pts/0    00:00:00 ./run 3000 3 100 0  # main process
adminpc     9576    4618    9578 95    4 12:05 pts/0    00:00:02 ./run 3000 3 100 0  # thread 1
adminpc     9576    4618    9579 95    4 12:05 pts/0    00:00:02 ./run 3000 3 100 0  # thread 2
adminpc     9576    4618    9580 95    4 12:05 pts/0    00:00:02 ./run 3000 3 100 0  # thread 3

--------------------------------------------------------------------------------

Elapsed Time (Matrix_dimension=3000, threads=4, mod_value=100, print_switch=0):
Start time: 1757572369.906213
End time  : 1757572388.821597
Matrix multiplication time (seconds): 18.915384

Thread Listing (4 worker threads + 1 main thread) : After running ps -eLf | grep run

adminpc     9400    4618    9400  1    5 12:02 pts/0    00:00:00 ./run 3000 4 100 0   # Main process
adminpc     9400    4618    9401 99    5 12:02 pts/0    00:00:05 ./run 3000 4 100 0   # Thread 1
adminpc     9400    4618    9402 99    5 12:02 pts/0    00:00:05 ./run 3000 4 100 0   # Thread 2
adminpc     9400    4618    9403 99    5 12:02 pts/0    00:00:05 ./run 3000 4 100 0   # Thread 3
adminpc     9400    4618    9404 99    5 12:02 pts/0    00:00:05 ./run 3000 4 100 0   # Thread 4

--------------------------------------------------------------------------------

Elapsed Time (Matrix_dimension=3000, threads=5, mod_value=100, print_switch=0):
Start time: 1757572237.305895
End time  : 1757572252.083196
Matrix multiplication time (seconds): 14.777301

Thread Listing (5 worker threads + 1 main thread) : After running ps -eLf | grep run

adminpc    10217    4618   10217  2    6 12:33 pts/0    00:00:00 ./run 3000 5 100 0   # main process
adminpc    10217    4618   10218 88    6 12:33 pts/0    00:00:03 ./run 3000 5 100 0   # thread 1
adminpc    10217    4618   10219 88    6 12:33 pts/0    00:00:03 ./run 3000 5 100 0   # thread 2
adminpc    10217    4618   10220 88    6 12:33 pts/0    00:00:03 ./run 3000 5 100 0   # thread 3
adminpc    10217    4618   10221 88    6 12:33 pts/0    00:00:03 ./run 3000 5 100 0   # thread 4
adminpc    10217    4618   10222 88    6 12:33 pts/0    00:00:03 ./run 3000 5 100 0   # thread 5

--------------------------------------------------------------------------------

Elapsed Time (Matrix_dimension=3000, threads=6, mod_value=100, print_switch=0):
Start time: 1757572197.786799
End time  : 1757572209.541243
Matrix multiplication time (seconds): 11.754444

Thread Listing (6 worker threads + 1 main thread) : After running ps -eLf | grep run

adminpc     9208    4618    9208  0    7 11:59 pts/0    00:00:00 ./run 3000 6 100 0     # main process
adminpc     9208    4618    9209 99    7 11:59 pts/0    00:00:11 ./run 3000 6 100 0     # thread 1
adminpc     9208    4618    9210 99    7 11:59 pts/0    00:00:11 ./run 3000 6 100 0     # thread 2
adminpc     9208    4618    9211 99    7 11:59 pts/0    00:00:11 ./run 3000 6 100 0     # thread 3
adminpc     9208    4618    9212 99    7 11:59 pts/0    00:00:11 ./run 3000 6 100 0     # thread 4
adminpc     9208    4618    9213 99    7 11:59 pts/0    00:00:11 ./run 3000 6 100 0     # thread 5
adminpc     9208    4618    9214 99    7 11:59 pts/0    00:00:11 ./run 3000 6 100 0     # thread 6


============================================================================
*/

#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <sys/time.h>
#include <errno.h>

typedef struct {
    int start_row;
    int end_row;
    unsigned char **A;
    unsigned char **B;
    unsigned long long **C;
    int size;
} thread_arg_t;

// Function to print a matrix of unsigned char
void print_matrix_uc(unsigned char **mat, int n, const char* name) {
    printf("%s = \n", name);
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++)
            printf("%3u ", mat[i][j]);
        printf("\n");
    }
}

// Function to print a matrix of unsigned long long (for result)
void print_matrix_ull(unsigned long long **mat, int n, const char* name) {
    printf("%s = \n", name);
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++)
            printf("%8llu ", mat[i][j]);
        printf("\n");
    }
}

void* multiply_thread(void* arg) {
    thread_arg_t *targ = (thread_arg_t*)arg;
    int i, j, k, n = targ->size;
    unsigned char **A = targ->A;
    unsigned char **B = targ->B;
    unsigned long long **C = targ->C;

    for (i = targ->start_row; i < targ->end_row; i++) {
        for (j = 0; j < n; j++) {
            unsigned long long sum = 0;
            for (k = 0; k < n; k++)
                sum += ((unsigned long long)A[i][k]) * ((unsigned long long)B[k][j]);
            C[i][j] = sum;
        }
    }
    pthread_exit(NULL);
}

// Main function starts from here
int main(int argc, char* argv[]) {
    if (argc != 5) {
        fprintf(stderr, "Usage: %s <matrix_size> <num_threads> <mod_value> <print_switch>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    int n = atoi(argv[1]);
    int num_threads = atoi(argv[2]);
    int mod_value = atoi(argv[3]);
    int print_switch = atoi(argv[4]);

    if (n < 1 || num_threads < 1 || mod_value < 1) {
        fprintf(stderr, "Invalid args.\n");
        exit(EXIT_FAILURE);
    }

    // Matrix allocation
    unsigned char **A = malloc(n * sizeof(unsigned char*));
    unsigned char **B = malloc(n * sizeof(unsigned char*));
    unsigned long long **C = malloc(n * sizeof(unsigned long long*));
    if (!A || !B || !C) {
        perror("Matrix allocation failed");
        exit(EXIT_FAILURE);
    }
    for (int i = 0; i < n; i++) {
        A[i] = malloc(n * sizeof(unsigned char));
        B[i] = malloc(n * sizeof(unsigned char));
        C[i] = malloc(n * sizeof(unsigned long long));
        if (!A[i] || !B[i] || !C[i]) {
            perror("Matrix row allocation failed");
            exit(EXIT_FAILURE);
        }
    }

    // Matrix initialization with random values in [0, mod_value-1]
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++) {
            A[i][j] = rand() % mod_value;
            B[i][j] = rand() % mod_value;
        }

    // Print input matrices if switch == 1
    if (print_switch == 1) {
        print_matrix_uc(A, n, "A");
        print_matrix_uc(B, n, "B");
    }

    // Multithreaded multiplication & timing
    pthread_t* threads = malloc(num_threads * sizeof(pthread_t));
    thread_arg_t* targs = malloc(num_threads * sizeof(thread_arg_t));
    if (!threads || !targs) {
        perror("Thread allocation failed");
        exit(EXIT_FAILURE);
    }

    struct timeval t_start, t_end;

    // --- NEW: Print Start Time ---
    gettimeofday(&t_start, NULL);
    printf("Start time: %ld.%06ld\n", (long)t_start.tv_sec, (long)t_start.tv_usec);

    // Assign rows per thread
    int rows_per_thread = n / num_threads;
    int leftover_rows = n % num_threads;
    int curr_row = 0;
    for (int t = 0; t < num_threads; t++) {
        targs[t].start_row = curr_row;
        targs[t].end_row = curr_row + rows_per_thread + (t < leftover_rows ? 1 : 0);
        targs[t].A = A;
        targs[t].B = B;
        targs[t].C = C;
        targs[t].size = n;
        curr_row = targs[t].end_row;

        int ret = pthread_create(&threads[t], NULL, multiply_thread, &targs[t]);
        if (ret) {
            perror("pthread_create failed");
            exit(EXIT_FAILURE);
        }
    }

    // Wait for all threads to finish
    for (int t = 0; t < num_threads; t++) {
        int ret = pthread_join(threads[t], NULL);
        if (ret) {
            perror("pthread_join failed");
            exit(EXIT_FAILURE);
        }
    }

    // --- NEW: Print End Time ---
    gettimeofday(&t_end, NULL);
    printf("End time  : %ld.%06ld\n", (long)t_end.tv_sec, (long)t_end.tv_usec);

    double elapsed = (t_end.tv_sec - t_start.tv_sec) + (t_end.tv_usec - t_start.tv_usec)/1e6;
    printf("Matrix multiplication time (seconds): %.6lf\n", elapsed);

    // Print result matrix if switch == 1
    if (print_switch == 1)
        print_matrix_ull(C, n, "Result");

    // Free memory
    for (int i = 0; i < n; i++) {
        free(A[i]);
        free(B[i]);
        free(C[i]);
    }
    free(A);
    free(B);
    free(C);
    free(threads);
    free(targs);

    return 0;
}
