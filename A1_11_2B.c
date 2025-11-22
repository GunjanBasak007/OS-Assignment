/*
==================================================================================
Team Member 1 Name        : Chirantan Biswas
Team Member 1 Roll No     : 302411001002
Team Member 2 Name        : Gunjan Basak
Team Member 2 Roll No     : 302411001001
Team Member 3 Name        : Avijit Goswami
Team Member 3 Roll No     : 302411001005

Assignment  : Assignment 2(B) - IPC using Named Pipe (FIFO)
File Name   : A2_11_2B.c
Input       : Command line argument - path of the 1GB file to transfer
Output      : Transfer 1GB file from parent to child using FIFO, then back,
              compares original and returned files are identical,
              and prints the total time taken for double transfer.
Compilation : gcc -Wall -Wextra -o A2_11_2B A2_11_2B.c
              # Must be WARNING free
Execution   : ./A2_11_2B <1GB_file_path>

Command for creating a temporary 1GB file(if needed) : dd if=/dev/zero of=<file_name>.bin bs=1M count=1024

Example outputs and commands to create fifo (though the program creates fifos' automatically) and large file:

$ ls -l fifo_parent_child fifo_child_parent 1gbfile.bin
prw-r--r-- 1 user user 0 Aug 7 11:00 fifo_parent_child
prw-r--r-- 1 user user 0 Aug 7 11:00 fifo_child_parent
-rw-r--r-- 1 user user 1073741824 Aug 7 10:55 1gbfile.bin

Time taken for double transfer: 7.2569 seconds

==================================================================================
*/

#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include <string.h>
#include <errno.h>
#include <time.h>

#define FIFO1 "fifo_parent_child"
#define FIFO2 "fifo_child_parent"
#define BUFFER_SIZE 8192  // 8 KB buffer for transfer

void perror_exit(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <1GB_file_path>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    const char *input_file = argv[1];
    const char *parent_to_child_file = "received_from_parent.bin";
    const char *child_to_parent_file = "returned_from_child.bin";

    // Create FIFOs
    if ((mkfifo(FIFO1, 0666) == -1) && errno != EEXIST) {
        perror_exit("mkfifo FIFO1");
    }
    if ((mkfifo(FIFO2, 0666) == -1) && errno != EEXIST) {
        perror_exit("mkfifo FIFO2");
    }

    pid_t pid = fork();
    if (pid < 0) {
        perror_exit("fork");
    } else if (pid == 0) {
        // Child Process

        // Open FIFO for reading from parent
        int fd_read_fifo = open(FIFO1, O_RDONLY);
        if (fd_read_fifo == -1)
            perror_exit("Child: open FIFO1 for reading");

        // Open output file to write received data from parent
        int fd_file_out = open(parent_to_child_file, O_WRONLY | O_CREAT | O_TRUNC, 0644);
        if (fd_file_out == -1)
            perror_exit("Child: open output file for writing");

        char buffer[BUFFER_SIZE];
        ssize_t n;
        while ((n = read(fd_read_fifo, buffer, sizeof(buffer))) > 0) {
            if (write(fd_file_out, buffer, n) != n) {
                perror_exit("Child: write to output file failed");
            }
        }
        if (n < 0)
            perror_exit("Child: read from FIFO1 failed");

        close(fd_read_fifo);
        close(fd_file_out);

        // Now child sends file back to parent using FIFO2

        // Open FIFO for writing to parent
        int fd_write_fifo = open(FIFO2, O_WRONLY);
        if (fd_write_fifo == -1)
            perror_exit("Child: open FIFO2 for writing");

        // Open the received file for reading to send back
        fd_file_out = open(parent_to_child_file, O_RDONLY);
        if (fd_file_out == -1)
            perror_exit("Child: open received file for reading");

        while ((n = read(fd_file_out, buffer, sizeof(buffer))) > 0) {
            if (write(fd_write_fifo, buffer, n) != n) {
                perror_exit("Child: write to FIFO2 failed");
            }
        }
        if (n < 0)
            perror_exit("Child: read from received file failed");

        close(fd_write_fifo);
        close(fd_file_out);

        exit(EXIT_SUCCESS);
    } else {
        // Parent Process

        struct timespec start, end;
        double time_taken;

        // Record start time
        if (clock_gettime(CLOCK_MONOTONIC, &start) == -1) {
            perror_exit("clock_gettime start");
        }

        // Open FIFO for writing to child
        int fd_write_fifo = open(FIFO1, O_WRONLY);
        if (fd_write_fifo == -1)
            perror_exit("Parent: open FIFO1 for writing");

        // Open input file (1GB file) for reading
        int fd_file_in = open(input_file, O_RDONLY);
        if (fd_file_in == -1)
            perror_exit("Parent: open input file for reading");

        char buffer[BUFFER_SIZE];
        ssize_t n;
        while ((n = read(fd_file_in, buffer, sizeof(buffer))) > 0) {
            if (write(fd_write_fifo, buffer, n) != n) {
                perror_exit("Parent: write to FIFO1 failed");
            }
        }
        if (n < 0)
            perror_exit("Parent: read input file failed");

        close(fd_write_fifo);
        close(fd_file_in);

        // Open FIFO for reading the returned file from child
        int fd_read_fifo = open(FIFO2, O_RDONLY);
        if (fd_read_fifo == -1)
            perror_exit("Parent: open FIFO2 for reading");

        // Open output file to store returned file from child
        int fd_file_out = open(child_to_parent_file, O_WRONLY | O_CREAT | O_TRUNC, 0644);
        if (fd_file_out == -1)
            perror_exit("Parent: open output file for writing");

        while ((n = read(fd_read_fifo, buffer, sizeof(buffer))) > 0) {
            if (write(fd_file_out, buffer, n) != n) {
                perror_exit("Parent: write to output file failed");
            }
        }
        if (n < 0)
            perror_exit("Parent: read from FIFO2 failed");

        close(fd_read_fifo);
        close(fd_file_out);

        // Wait for child to finish
        wait(NULL);

        // Record end time
        if (clock_gettime(CLOCK_MONOTONIC, &end) == -1) {
            perror_exit("clock_gettime end");
        }

        // Compute elapsed time in seconds with microsecond precision
        time_taken = (end.tv_sec - start.tv_sec) + 
                     (end.tv_nsec - start.tv_nsec) / 1e9;

        // Compare files using system cmp command
        char cmp_command[512];
        snprintf(cmp_command, sizeof(cmp_command), "cmp --silent %s %s", input_file, child_to_parent_file);
        int cmp_res = system(cmp_command);

        if (cmp_res == 0) {
            printf("Files are identical.\n");
        } else {
            printf("Files differ!\n");
        }

        printf("Time taken for double transfer: %.6f seconds\n", time_taken);

        // Remove FIFOs
        unlink(FIFO1);
        unlink(FIFO2);

        return 0;
    }
}

