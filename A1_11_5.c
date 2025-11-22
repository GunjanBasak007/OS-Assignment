/*

=========================================================
Team Member 1 Name        : Chirantan Biswas
Team Member 1 Roll No     : 302411001002
Team Member 2 Name        : Gunjan Basak
Team Member 2 Roll No     : 302411001001
Team Member 3 Name        : Avijit Goswami
Team Member 3 Roll No     : 302411001005

Assignment  : Assignment 5 - Threads, Synchronization & Shared Memory
File Name   : A1_11_5.c
Input       : Command line argument N (number of random pairs; each pair (X,Y))
Output      : Table of Pairs(X,Y), A (X*Y), B (2X+2Y+1), C (B/A)
Compilation : gcc -Wall -pthread A1_11_5.c -o prog5
              # Ensure compilation is WARNING free

Execution   : ./prog5 <N>
              # Example: ./prog5 5

============== Output after execution =================

adminpc@adminpc-HP-Pro-Tower-280-G9-PCI-Desktop-PC:~/Desktop/chirantan$ ./run 7

Pairs(X,Y)	A	B	C
---------------------------------------
(3,2)		6	11	1.83
(9,7)		63	33	0.52
(7,9)		63	33	0.52
(4,9)		36	27	0.75
(7,8)		56	31	0.55
(6,4)		24	21	0.88
(5,3)		15	17	1.13

To check shared memory (run before IPC_RMID):
  ipcs -m


===================================================


Shared Memory Status (sample after execution):
============== Output of `ipcs -m` =================

------ Shared Memory Segments --------
key        shmid      owner      perms      bytes      nattch     status      
0x00000000 6          adminpc    600        524288     2          dest         
0x00000000 9          adminpc    600        524288     2          dest   

===================================================

Description:
- Uses command line argument for N (number of pairs); no scanf().
- Main process creates shared memory segment for N pairs.
- Generates N random pairs (X, Y) where both < 10.
- Spawns 3 threads:
    - Th1: computes A = X*Y.
    - Th2: computes B = 2X+2Y+1.
    - Th3: computes C = B/A.
- Synchronization ensures correct order.
- After computation, displays table of results.
- Proper use of perror for error handling.
- Indentation, file naming, and output format as per guidelines.
=========================================================

*/

#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <sys/shm.h>
#include <unistd.h>
#include <errno.h>
#include <string.h>
#include <sys/types.h>
#include <time.h>

#define MAX_PAIRS 100

typedef struct {
    int x, y;
    int A, B;
    float C;
    int readyA, readyB, readyC; // Used for synchronization
} SharedEntry;

typedef struct {
    SharedEntry *entries;
    int nPairs;
} SharedMemory;

pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t condA = PTHREAD_COND_INITIALIZER;
pthread_cond_t condB = PTHREAD_COND_INITIALIZER;

void* thread1_A(void* arg) {
    SharedMemory *shm = (SharedMemory *)arg;
    for (int i = 0; i < shm->nPairs; ++i) {
        pthread_mutex_lock(&mutex);
        shm->entries[i].A = shm->entries[i].x * shm->entries[i].y;
        shm->entries[i].readyA = 1;
        pthread_cond_signal(&condA);
        pthread_mutex_unlock(&mutex);
    }
    pthread_exit(NULL);
}

void* thread2_B(void* arg) {
    SharedMemory *shm = (SharedMemory *)arg;
    for (int i = 0; i < shm->nPairs; ++i) {
        pthread_mutex_lock(&mutex);
        while (!shm->entries[i].readyA)
            pthread_cond_wait(&condA, &mutex);
        shm->entries[i].B = 2 * shm->entries[i].x + 2 * shm->entries[i].y + 1;
        shm->entries[i].readyB = 1;
        pthread_cond_signal(&condB);
        pthread_mutex_unlock(&mutex);
    }
    pthread_exit(NULL);
}

void* thread3_C(void* arg) {
    SharedMemory *shm = (SharedMemory *)arg;
    for (int i = 0; i < shm->nPairs; ++i) {
        pthread_mutex_lock(&mutex);
        while (!shm->entries[i].readyB)
            pthread_cond_wait(&condB, &mutex);
        if (shm->entries[i].A != 0)
            shm->entries[i].C = (float)shm->entries[i].B / shm->entries[i].A;
        else
            shm->entries[i].C = 0.0; // avoid divide by zero
        shm->entries[i].readyC = 1;
        pthread_mutex_unlock(&mutex);
    }
    pthread_exit(NULL);
}

int main(int argc, char *argv[]) {
    // Argument check
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <N>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    int nPairs = atoi(argv[1]);
    if (nPairs <= 0 || nPairs > MAX_PAIRS) {
        fprintf(stderr, "Error: N must be between 1 and %d\n", MAX_PAIRS);
        exit(EXIT_FAILURE);
    }

    // Shared memory segment
    int shmid = shmget(IPC_PRIVATE, nPairs * sizeof(SharedEntry), IPC_CREAT | 0666);
    if (shmid < 0) {
        perror("shmget");
        exit(EXIT_FAILURE);
    }

    SharedEntry *entries = (SharedEntry *)shmat(shmid, NULL, 0);
    if (entries == (void *)-1) {
        perror("shmat");
        exit(EXIT_FAILURE);
    }

    // Initialize random number generator
    srand(time(NULL));
    for (int i = 0; i < nPairs; ++i) {
        entries[i].x = rand() % 10;
        entries[i].y = rand() % 10;
        entries[i].readyA = entries[i].readyB = entries[i].readyC = 0;
        entries[i].A = entries[i].B = 0;
        entries[i].C = 0.0;
    }

    SharedMemory shm;
    shm.entries = entries;
    shm.nPairs = nPairs;

    // Create threads
    pthread_t tid1, tid2, tid3;
    int rc;
    rc = pthread_create(&tid1, NULL, thread1_A, &shm);
    if (rc) perror("pthread_create for Th1");

    rc = pthread_create(&tid2, NULL, thread2_B, &shm);
    if (rc) perror("pthread_create for Th2");

    rc = pthread_create(&tid3, NULL, thread3_C, &shm);
    if (rc) perror("pthread_create for Th3");

    pthread_join(tid1, NULL);
    pthread_join(tid2, NULL);
    pthread_join(tid3, NULL);

    // Output table format as requested
    printf("\nPairs(X,Y)\tA\tB\tC\n");
    printf("---------------------------------------\n");
    for (int i = 0; i < nPairs; ++i){
      if (entries[i].C == 0.0f)
        printf("(%d,%d)\t\t%d\t%d\t%s\n", entries[i].x, entries[i].y,
           entries[i].A, entries[i].B, "undefined");
      else
        printf("(%d,%d)\t\t%d\t%d\t%.2f\n", entries[i].x, entries[i].y,
           entries[i].A, entries[i].B, entries[i].C);

    }

    // Detach and remove shared memory
    if (shmdt(entries) == -1) perror("shmdt");
    if (shmctl(shmid, IPC_RMID, NULL) == -1) perror("shmctl");

    printf("\nTo check shared memory (run before IPC_RMID):\n  ipcs -m\n");

    return 0;
}
