/*

======================================================
Team Member 1 Name      : Chirantan Biswas
Team Member 1 Roll No   : 302411001002
Team Member 2 Name      : Gunjan Basak
Team Member 2 Roll No   : 302411001001
Team Member 3 Name      : Avijit Goswami
Team Member 3 Roll No   : 302411001005

Assignment  : Assignment 2(A) - SIGNAL Handling
File Name   : A1_11_2A.c
Input       : No command line input required.
Output      : On pressing Ctrl+C (SIGINT), prints "Ha Ha, Not Stopping"
Compilation : gcc -Wall -Wextra -o A1_11_2A A1_11_2A.c
              # Must be WARNING free
Execution   : ./A1_11_2A

How to Stop (Kill the process)  : Ctrl + \
=======================================================

*/

#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>

/* Signal handler for SIGINT */
void sigint_handler(int sig) {
    (void)sig; /* Unused parameter */
    printf("Ha Ha, Not Stopping\n");
    fflush(stdout);
}

int main(int argc, char *argv[]) {
    /* Check for unwanted command-line arguments */
    if (argc != 1) {
        fprintf(stderr, "Usage: %s\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    /* Set handler for SIGINT */
    if (signal(SIGINT, sigint_handler) == SIG_ERR) {
        perror("signal");
        exit(EXIT_FAILURE);
    }

    /* Infinite loop: press Ctrl+C to test */
    while (1) {
        pause(); /* Wait for signals */
    }

    return 0;
}
