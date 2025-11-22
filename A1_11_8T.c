/*
 * Team member 1 name: Chirantan Biswas
 * Team member 1 roll number: 302411001002
 * Team member 2 name: Gunjan Basak
 * Team member 2 roll number: 302411001001
 * Team member 3 name: Avijit Goswami
 * Team member 3 roll number: 302411001005

 * Assignment_8T_A1_FIFO - IPC using Named Pipe (FIFO)
 * 
 * Description:
 * This program creates two child processes and transfers a 1GB file through
 * three FIFOs in a circular manner:
 * Parent -> FIFO1 -> Child1 -> FIFO2 -> Child2 -> FIFO3 -> Parent
 * 
 * File_Name: A1_11_8T.c
 * 
 * Execution Steps:
 * 1. Create a 1GB test file:
 *    dd if=/dev/urandom of=testfile.dat bs=1M count=1024
 * 
 * 2. Compile the program:
 *    gcc -o test_run A1_11_8T.c -Wall
 * 
 * 3. Run the program:
 *    ./test_run testfile.dat
 * 
 * 4. View FIFOs and files:
 *    ls -l testfile.dat received_file.dat fifo1 fifo2 fifo3
 * 
 * Sample Output (ls -l):
 
   	total 3704268
	-rw-rw-r-- 1 adminpc adminpc      15869 Oct 30 12:23 A1_11_8T.c
	-rw-rw-r-- 1 adminpc adminpc 1073741824 Jul 30 12:14 large_file
	-rw-rw-r-- 1 adminpc adminpc  571885323 Oct 30 12:14 largefile.dat
	-rw-r--r-- 1 adminpc adminpc 1073741824 Oct 30 12:34 received_file.dat
	-rw-rw-r-- 1 adminpc adminpc 1073741824 Oct 30 11:57 source_file
	-rw-rw-r-- 1 adminpc adminpc 1073741824 Oct 30 12:26 testfile.dat
	-rwxrwxr-x 1 adminpc adminpc      22288 Oct 30 12:34 test_run
	
* Sample Output (after running ls -l testfile.dat received_file.dat fifo1 fifo2 fifo3):
 
 adminpc@ADMINPC:~/Desktop/chirantan$ ls -l testfile.dat received_file.dat fifo1 fifo2 fifo3
 ls: cannot access 'fifo1': No such file or directory
 ls: cannot access 'fifo2': No such file or directory
 ls: cannot access 'fifo3': No such file or directory
 -rw-r--r-- 1 adminpc adminpc 1073741824 Oct 30 12:34 received_file.dat
 -rw-rw-r-- 1 adminpc adminpc 1073741824 Oct 30 12:26 testfile.dat

 * Sample Execution Output:

 =================================================
 FIFO Triple Transfer Program
 =================================================
 Created FIFO: fifo1
 Created FIFO: fifo2
 Created FIFO: fifo3
 Input file size: 1073741824 bytes (1024.00 MB)

 Starting triple transfer...

 [Child1] Ready - waiting to receive from Parent via FIFO1...
 [Child2] Ready - waiting to receive from Child1 via FIFO2...
 [Parent] Receiving from Child2 via FIFO3...
 [Parent] Starting transfer to Child1 via FIFO1...
 [Child1] Receiving data and forwarding to Child2...
 [Child2] Receiving data and forwarding to Parent...
 [Child1] Transfer complete: 1073741824 bytes
 [Child2] Transfer complete: 1073741824 bytes

 Transfer Statistics:
 -------------------
 Total bytes transferred: 1073741824
 Total time taken: 1.619 seconds
 Average throughput: 632.43 MB/s

 File comparison result: Files are identical ✓

 Cleanup completed successfully.
 =================================================

 */

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <string.h>
#include <time.h>
#include <errno.h>
#include <signal.h>

#define FIFO1 "fifo1"
#define FIFO2 "fifo2"
#define FIFO3 "fifo3"
#define OUTPUT_FILE "received_file.dat"
#define BUFFER_SIZE (256 * 1024) // 256KB buffer for efficient transfer

// Function prototypes
void cleanup_fifos();
void signal_handler(int signum);
void print_error(const char *msg);
double get_time_diff(struct timespec start, struct timespec end);

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <input_file>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    char *input_file = argv[1];
    pid_t child1_pid, child2_pid;
    struct timespec start_time, end_time;
    int status;
    
    // Register signal handler for cleanup
    signal(SIGINT, signal_handler);
    signal(SIGTERM, signal_handler);

    printf("=================================================\n");
    printf("FIFO Triple Transfer Program\n");
    printf("=================================================\n");

    // Clean up any existing FIFOs
    cleanup_fifos();

    // Create FIFOs
    if (mkfifo(FIFO1, 0666) == -1) {
        print_error("Error creating FIFO1");
        exit(EXIT_FAILURE);
    }
    printf("Created FIFO: %s\n", FIFO1);

    if (mkfifo(FIFO2, 0666) == -1) {
        print_error("Error creating FIFO2");
        cleanup_fifos();
        exit(EXIT_FAILURE);
    }
    printf("Created FIFO: %s\n", FIFO2);

    if (mkfifo(FIFO3, 0666) == -1) {
        print_error("Error creating FIFO3");
        cleanup_fifos();
        exit(EXIT_FAILURE);
    }
    printf("Created FIFO: %s\n", FIFO3);

    // Get input file size
    struct stat st;
    if (stat(input_file, &st) == -1) {
        print_error("Error getting file size");
        cleanup_fifos();
        exit(EXIT_FAILURE);
    }
    printf("Input file size: %ld bytes (%.2f MB)\n\n", 
           st.st_size, st.st_size / (1024.0 * 1024.0));

    printf("Starting triple transfer...\n\n");

    // Record start time
    clock_gettime(CLOCK_MONOTONIC, &start_time);

    // Create Child1
    child1_pid = fork();
    
    if (child1_pid == -1) {
        print_error("Error creating Child1");
        cleanup_fifos();
        exit(EXIT_FAILURE);
    }

    if (child1_pid == 0) {
        // CHILD1 PROCESS
        printf("[Child1] Ready - waiting to receive from Parent via FIFO1...\n");
        fflush(stdout);
        
        // Open FIFO1 for reading (blocks until parent opens for writing)
        int fd_read = open(FIFO1, O_RDONLY);
        if (fd_read == -1) {
            print_error("[Child1] Error opening FIFO1 for reading");
            exit(EXIT_FAILURE);
        }

        // Open FIFO2 for writing (blocks until child2 opens for reading)
        int fd_write = open(FIFO2, O_WRONLY);
        if (fd_write == -1) {
            print_error("[Child1] Error opening FIFO2 for writing");
            close(fd_read);
            exit(EXIT_FAILURE);
        }

        printf("[Child1] Receiving data and forwarding to Child2...\n");
        fflush(stdout);

        // Transfer data from FIFO1 to FIFO2
        char *buffer = (char *)malloc(BUFFER_SIZE);
        if (!buffer) {
            print_error("[Child1] Memory allocation failed");
            close(fd_read);
            close(fd_write);
            exit(EXIT_FAILURE);
        }

        ssize_t bytes_read, bytes_written;
        long long total_bytes = 0;
        
        while ((bytes_read = read(fd_read, buffer, BUFFER_SIZE)) > 0) {
            ssize_t total_written = 0;
            while (total_written < bytes_read) {
                bytes_written = write(fd_write, buffer + total_written, 
                                     bytes_read - total_written);
                if (bytes_written == -1) {
                    print_error("[Child1] Error writing to FIFO2");
                    free(buffer);
                    close(fd_read);
                    close(fd_write);
                    exit(EXIT_FAILURE);
                }
                total_written += bytes_written;
            }
            total_bytes += bytes_read;
        }

        printf("[Child1] Transfer complete: %lld bytes\n", total_bytes);
        fflush(stdout);

        free(buffer);
        close(fd_read);
        close(fd_write);
        exit(EXIT_SUCCESS);
    }

    // Small delay to ensure Child1 is ready
    usleep(100000); // 100ms

    // Create Child2 in parent process
    child2_pid = fork();
    
    if (child2_pid == -1) {
        print_error("Error creating Child2");
        kill(child1_pid, SIGTERM);
        waitpid(child1_pid, NULL, 0);
        cleanup_fifos();
        exit(EXIT_FAILURE);
    }

    if (child2_pid == 0) {
        // CHILD2 PROCESS
        printf("[Child2] Ready - waiting to receive from Child1 via FIFO2...\n");
        fflush(stdout);
        
        // Open FIFO2 for reading (blocks until child1 opens for writing)
        int fd_read = open(FIFO2, O_RDONLY);
        if (fd_read == -1) {
            print_error("[Child2] Error opening FIFO2 for reading");
            exit(EXIT_FAILURE);
        }

        // Open FIFO3 for writing (blocks until parent opens for reading)
        int fd_write = open(FIFO3, O_WRONLY);
        if (fd_write == -1) {
            print_error("[Child2] Error opening FIFO3 for writing");
            close(fd_read);
            exit(EXIT_FAILURE);
        }

        printf("[Child2] Receiving data and forwarding to Parent...\n");
        fflush(stdout);

        // Transfer data from FIFO2 to FIFO3
        char *buffer = (char *)malloc(BUFFER_SIZE);
        if (!buffer) {
            print_error("[Child2] Memory allocation failed");
            close(fd_read);
            close(fd_write);
            exit(EXIT_FAILURE);
        }

        ssize_t bytes_read, bytes_written;
        long long total_bytes = 0;
        
        while ((bytes_read = read(fd_read, buffer, BUFFER_SIZE)) > 0) {
            ssize_t total_written = 0;
            while (total_written < bytes_read) {
                bytes_written = write(fd_write, buffer + total_written, 
                                     bytes_read - total_written);
                if (bytes_written == -1) {
                    print_error("[Child2] Error writing to FIFO3");
                    free(buffer);
                    close(fd_read);
                    close(fd_write);
                    exit(EXIT_FAILURE);
                }
                total_written += bytes_written;
            }
            total_bytes += bytes_read;
        }

        printf("[Child2] Transfer complete: %lld bytes\n", total_bytes);
        fflush(stdout);

        free(buffer);
        close(fd_read);
        close(fd_write);
        exit(EXIT_SUCCESS);
    }

    // PARENT PROCESS
    // Small delay to ensure both children are ready
    usleep(200000); // 200ms

    // Fork a process to read from FIFO3 and write to output file
    pid_t reader_pid = fork();
    
    if (reader_pid == -1) {
        print_error("[Parent] Error creating reader process");
        kill(child1_pid, SIGTERM);
        kill(child2_pid, SIGTERM);
        waitpid(child1_pid, NULL, 0);
        waitpid(child2_pid, NULL, 0);
        cleanup_fifos();
        exit(EXIT_FAILURE);
    }

    if (reader_pid == 0) {
        // READER PROCESS - receives data from FIFO3
        printf("[Parent] Receiving from Child2 via FIFO3...\n");
        fflush(stdout);
        
        int fd_read = open(FIFO3, O_RDONLY);
        if (fd_read == -1) {
            print_error("[Reader] Error opening FIFO3 for reading");
            exit(EXIT_FAILURE);
        }
        
        int fd_output = open(OUTPUT_FILE, O_WRONLY | O_CREAT | O_TRUNC, 0644);
        if (fd_output == -1) {
            print_error("[Reader] Error opening output file");
            close(fd_read);
            exit(EXIT_FAILURE);
        }

        char *buffer = (char *)malloc(BUFFER_SIZE);
        if (!buffer) {
            print_error("[Reader] Memory allocation failed");
            close(fd_read);
            close(fd_output);
            exit(EXIT_FAILURE);
        }

        ssize_t bytes_read, bytes_written;
        long long total_bytes = 0;
        
        while ((bytes_read = read(fd_read, buffer, BUFFER_SIZE)) > 0) {
            ssize_t total_written = 0;
            while (total_written < bytes_read) {
                bytes_written = write(fd_output, buffer + total_written, 
                                     bytes_read - total_written);
                if (bytes_written == -1) {
                    print_error("[Reader] Error writing to output file");
                    free(buffer);
                    close(fd_read);
                    close(fd_output);
                    exit(EXIT_FAILURE);
                }
                total_written += bytes_written;
            }
            total_bytes += bytes_read;
        }

        free(buffer);
        close(fd_read);
        close(fd_output);
        
        // Write total bytes to a temporary file for parent to read
        FILE *fp = fopen(".transfer_stats", "w");
        if (fp) {
            fprintf(fp, "%lld", total_bytes);
            fclose(fp);
        }
        
        exit(EXIT_SUCCESS);
    }

    // PARENT continues - write to FIFO1
    usleep(100000); // Small delay to ensure reader is ready
    
    printf("[Parent] Starting transfer to Child1 via FIFO1...\n");
    fflush(stdout);
    
    int fd_input = open(input_file, O_RDONLY);
    if (fd_input == -1) {
        print_error("[Parent] Error opening input file");
        kill(reader_pid, SIGTERM);
        kill(child1_pid, SIGTERM);
        kill(child2_pid, SIGTERM);
        waitpid(reader_pid, NULL, 0);
        waitpid(child1_pid, NULL, 0);
        waitpid(child2_pid, NULL, 0);
        cleanup_fifos();
        exit(EXIT_FAILURE);
    }

    int fd_write = open(FIFO1, O_WRONLY);
    if (fd_write == -1) {
        print_error("[Parent] Error opening FIFO1 for writing");
        close(fd_input);
        kill(reader_pid, SIGTERM);
        kill(child1_pid, SIGTERM);
        kill(child2_pid, SIGTERM);
        waitpid(reader_pid, NULL, 0);
        waitpid(child1_pid, NULL, 0);
        waitpid(child2_pid, NULL, 0);
        cleanup_fifos();
        exit(EXIT_FAILURE);
    }

    char *buffer = (char *)malloc(BUFFER_SIZE);
    if (!buffer) {
        print_error("[Parent] Memory allocation failed");
        close(fd_input);
        close(fd_write);
        kill(reader_pid, SIGTERM);
        kill(child1_pid, SIGTERM);
        kill(child2_pid, SIGTERM);
        waitpid(reader_pid, NULL, 0);
        waitpid(child1_pid, NULL, 0);
        waitpid(child2_pid, NULL, 0);
        cleanup_fifos();
        exit(EXIT_FAILURE);
    }

    ssize_t bytes_read, bytes_written;
    while ((bytes_read = read(fd_input, buffer, BUFFER_SIZE)) > 0) {
        ssize_t total_written = 0;
        while (total_written < bytes_read) {
            bytes_written = write(fd_write, buffer + total_written, 
                                 bytes_read - total_written);
            if (bytes_written == -1) {
                print_error("[Parent] Error writing to FIFO1");
                free(buffer);
                close(fd_input);
                close(fd_write);
                kill(reader_pid, SIGTERM);
                kill(child1_pid, SIGTERM);
                kill(child2_pid, SIGTERM);
                waitpid(reader_pid, NULL, 0);
                waitpid(child1_pid, NULL, 0);
                waitpid(child2_pid, NULL, 0);
                cleanup_fifos();
                exit(EXIT_FAILURE);
            }
            total_written += bytes_written;
        }
    }

    free(buffer);
    close(fd_input);
    close(fd_write);

    // Wait for all child processes to complete
    waitpid(child1_pid, &status, 0);
    waitpid(child2_pid, &status, 0);
    waitpid(reader_pid, &status, 0);

    // Record end time
    clock_gettime(CLOCK_MONOTONIC, &end_time);
    double time_taken = get_time_diff(start_time, end_time);

    // Read total bytes from stats file
    long long total_bytes = 0;
    FILE *fp = fopen(".transfer_stats", "r");
    if (fp) {
        fscanf(fp, "%lld", &total_bytes);
        fclose(fp);
        unlink(".transfer_stats");
    }

    // Print statistics
    printf("\nTransfer Statistics:\n");
    printf("-------------------\n");
    printf("Total bytes transferred: %lld\n", total_bytes);
    printf("Total time taken: %.3f seconds\n", time_taken);
    if (time_taken > 0) {
        printf("Average throughput: %.2f MB/s\n", 
               (total_bytes / (1024.0 * 1024.0)) / time_taken);
    }

    // Compare files
    printf("\n");
    char cmd[512];
    snprintf(cmd, sizeof(cmd), "cmp -s %s %s", input_file, OUTPUT_FILE);
    
    if (system(cmd) == 0) {
        printf("File comparison result: Files are identical ✓\n");
    } else {
        printf("File comparison result: Files are different ✗\n");
    }

    // Cleanup
    cleanup_fifos();
    printf("\nCleanup completed successfully.\n");
    printf("=================================================\n");

    return EXIT_SUCCESS;
}

void cleanup_fifos() {
    unlink(FIFO1);
    unlink(FIFO2);
    unlink(FIFO3);
}

void signal_handler(int signum) {
    printf("\nReceived signal %d. Cleaning up...\n", signum);
    cleanup_fifos();
    exit(EXIT_FAILURE);
}

void print_error(const char *msg) {
    fprintf(stderr, "%s: %s\n", msg, strerror(errno));
}

double get_time_diff(struct timespec start, struct timespec end) {
    return (end.tv_sec - start.tv_sec) + 
           (end.tv_nsec - start.tv_nsec) / 1000000000.0;
}
