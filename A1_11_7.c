/*
==============================================================================
Team Member 1 Name       : Chirantan Biswas
Team Member 1 Roll No.   : 302411001002
Team Member 2 Name       : Gunjan Basak
Team Member 2 Roll No.   : 302411001001
Team Member 3 Name       : Avijit Goswami
Team Member 3 Roll No.   : 302411001005

Assignment : 7 - Avoiding DEADLOCK using Thread Programming
Input      : No direct input; uses command line for execution arguments.
Output     : Continuous display of Total_1, Total_2, Total_3, and Grand Total.

File Name: A1_11_7.c
Compilation: gcc -Wall -Wextra -pthread -o A1_11_7 A1_11_7.c
Execution: ./A1_11_7
How to stop the process: Ctrl + C

Mutex Locking Order To Avoid Deadlock:
    Always acquire the mutexes for Total_1, Total_2, and Total_3 in the same order
    (e.g., mutex_1 -> mutex_2 -> mutex_3), regardless of which variables are being
    modified by each thread.

Deadlock Creation Order:
    If threads lock mutexes in different orders (e.g., Th1 uses mutex_1 then mutex_2,
    Th2 uses mutex_2 then mutex_1), circular wait may occur and cause deadlock.

Output Sample:

./a1
Total_1: 99998 | Total_2: 100020 | Total_3: 99982 | Grand Total: 300000
Total_1: 100000 | Total_2: 100050 | Total_3: 99950 | Grand Total: 300000
Total_1: 100010 | Total_2: 100053 | Total_3: 99937 | Grand Total: 300000
Total_1: 100046 | Total_2: 100071 | Total_3: 99883 | Grand Total: 300000
Total_1: 100082 | Total_2: 100120 | Total_3: 99798 | Grand Total: 300000
Total_1: 100105 | Total_2: 100121 | Total_3: 99774 | Grand Total: 300000
Total_1: 100110 | Total_2: 100162 | Total_3: 99728 | Grand Total: 300000
Total_1: 100168 | Total_2: 100160 | Total_3: 99672 | Grand Total: 300000
Total_1: 100225 | Total_2: 100132 | Total_3: 99643 | Grand Total: 300000
Total_1: 100229 | Total_2: 100144 | Total_3: 99627 | Grand Total: 300000
Total_1: 100268 | Total_2: 100128 | Total_3: 99604 | Grand Total: 300000
Total_1: 381846 | Total_2: 99567 | Total_3: -181413 | Grand Total: 300000
Total_1: 381869 | Total_2: 99550 | Total_3: -181419 | Grand Total: 300000
Total_1: 381907 | Total_2: 99562 | Total_3: -181469 | Grand Total: 300000
Total_1: 381896 | Total_2: 99597 | Total_3: -181493 | Grand Total: 300000
Total_1: 381911 | Total_2: 99611 | Total_3: -181522 | Grand Total: 300000

==============================================================================
*/

#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <time.h>

// Global variables and mutexes
int Total_1 = 100000;
int Total_2 = 100000;
int Total_3 = 100000;
pthread_mutex_t mutex_1, mutex_2, mutex_3;

// Helper: lock all mutexes in order to avoid deadlock
void lock_all() {
    pthread_mutex_lock(&mutex_1);
    pthread_mutex_lock(&mutex_2);
    pthread_mutex_lock(&mutex_3);
}
void unlock_all() {
    pthread_mutex_unlock(&mutex_3);
    pthread_mutex_unlock(&mutex_2);
    pthread_mutex_unlock(&mutex_1);
}

// Thread Th1: modify Total_1 and either Total_2 or Total_3
void *thread_func_Th1(void *arg) {
    while(1) {
        int qty = rand() % 10 + 1;
        int choice = rand() % 2;
        lock_all();
        Total_1 -= qty;
        if (choice)
            Total_2 += qty;
        else
            Total_3 += qty;
        unlock_all();
        usleep(10000);
    }
    return NULL;
}

// Thread Th2: modify Total_2 and either Total_1 or Total_3
void *thread_func_Th2(void *arg) {
    while(1) {
        int qty = rand() % 20 + 1;
        int choice = rand() % 2;
        lock_all();
        Total_2 -= qty;
        if (choice)
            Total_1 += qty;
        else
            Total_3 += qty;
        unlock_all();
        usleep(10000);
    }
    return NULL;
}

// Thread Th3: modify Total_3 and either Total_1 or Total_2
void *thread_func_Th3(void *arg) {
    while(1) {
        int qty = rand() % 30 + 1;
        int choice = rand() % 2;
        lock_all();
        Total_3 -= qty;
        if (choice)
            Total_1 += qty;
        else
            Total_2 += qty;
        unlock_all();
        usleep(10000);
    }
    return NULL;
}

// Thread Th4: display totals
void *thread_func_Th4(void *arg) {
    while(1) {
        lock_all();
        int grand_total = Total_1 + Total_2 + Total_3;
        printf("Total_1: %d | Total_2: %d | Total_3: %d | Grand Total: %d\n",
               Total_1, Total_2, Total_3, grand_total);
        unlock_all();
        usleep(50000);
    }
    return NULL;
}

// Main function handles argument parsing, thread creation, and error checking
int main(int argc, char *argv[]) {
    srand(time(NULL));
    if (pthread_mutex_init(&mutex_1, NULL) != 0) perror("pthread_mutex_init Total_1");
    if (pthread_mutex_init(&mutex_2, NULL) != 0) perror("pthread_mutex_init Total_2");
    if (pthread_mutex_init(&mutex_3, NULL) != 0) perror("pthread_mutex_init Total_3");

    pthread_t Th1, Th2, Th3, Th4;

    if (pthread_create(&Th1, NULL, thread_func_Th1, NULL) != 0) perror("pthread_create Th1");
    if (pthread_create(&Th2, NULL, thread_func_Th2, NULL) != 0) perror("pthread_create Th2");
    if (pthread_create(&Th3, NULL, thread_func_Th3, NULL) != 0) perror("pthread_create Th3");
    if (pthread_create(&Th4, NULL, thread_func_Th4, NULL) != 0) perror("pthread_create Th4");

    pthread_join(Th1, NULL);
    pthread_join(Th2, NULL);
    pthread_join(Th3, NULL);
    pthread_join(Th4, NULL);

    pthread_mutex_destroy(&mutex_1);
    pthread_mutex_destroy(&mutex_2);
    pthread_mutex_destroy(&mutex_3);

    return 0;
}
