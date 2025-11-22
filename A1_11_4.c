/********************************************************************************

Team Member 1 Name:    Chirantan Biswas
Team Member 1 Roll No: 302411001002
Team Member 2 Name:    Gunjan Basak
Team Member 2 Roll No: 302411001001
Team Member 3 Name:    Avijit Goswami
Team Member 3 Roll No: 302411001005

Assignment: 4 - mmap and page fault
Group No: A1
Team No: 11
File Name: A1_11_4.c

Compilation: gcc -Wall -Wextra -o A1_11_4 A1_11_4.c

Execution: ./A1_11_4 <filename>

How to stop(kill the process): Ctrl + C

Description:
    - A big file (~8GB) is created using 'fallocate'.
    - A random offset (between 0 and 8GB) and a random byte (0-255) are generated.
    - The byte is written at the offset using pwrite().
    - The file is memory-mapped with mmap().
    - The byte at the same offset is read from memory and verified.
    - If mismatch occurs, program terminates with error.
    - This process runs in an infinite loop to continuously generate page faults.
    - In another terminal, run 'sar -B 1' to observe page faults increase.

sar -B 1 output snippet:
---------------------------------------------------

12:37:45 PM IST  pgpgin/s pgpgout/s   fault/s  majflt/s  pgfree/s pgscank/s pgscand/s pgsteal/s    %vmeff
12:38:05 PM IST      0.00     40.00     19.00      0.00    210.00      0.00      0.00      0.00      0.00
12:38:06 PM IST      0.00      0.00      1.00      0.00   5180.00      0.00      0.00      0.00      0.00
12:38:07 PM IST      0.00      0.00     14.00      0.00     95.00      0.00      0.00      0.00      0.00
12:38:08 PM IST      0.00      8.00      4.00      0.00     97.00      0.00      0.00      0.00      0.00
12:38:09 PM IST      0.00      0.00    236.00      0.00   1487.00      0.00      0.00      0.00      0.00
12:38:10 PM IST    496.00      0.00   7126.00      8.00   7510.00      0.00      0.00      0.00      0.00
12:38:11 PM IST    188.00     44.00  10959.00      2.00   3304.00      0.00      0.00      0.00      0.00
12:38:12 PM IST    384.00      0.00  56318.00      3.00  48755.00      0.00      0.00      0.00      0.00
12:38:13 PM IST   2304.00    436.00   9173.00      4.00  10295.00      0.00      0.00      0.00      0.00


...
********************************************************************************/

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <time.h>
#include <string.h>
#include <errno.h>

#define FILE_SIZE (8UL * 1024 * 1024 * 1024) // 8GB file size

int main(int argc, char *argv[]) {
    // Check for minimum required arguments
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <big_filename> [--sequential]\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    // Filename from command-line argument
    const char *filename = argv[1];

    // Open the file for reading and writing
    int fd = open(filename, O_RDWR);
    if (fd == -1) {
        perror("open"); // Print error message on failure
        exit(EXIT_FAILURE);
    }

    // Map the entire file into virtual address space (read-write, shared)
    void *map = mmap(NULL, FILE_SIZE, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
    if (map == MAP_FAILED) {
        perror("mmap"); // Error handling for mmap failure
        close(fd);
        exit(EXIT_FAILURE);
    }

    unsigned char *data = (unsigned char *)map;


     // Random mode: write and verify 10 random locations
     printf("Running in RANDOM mode...\n");

     // Seed random number generator
     srandom(time(NULL));

     while (1) {
         // Generate random 64-bit offset limited to file size
         off_t offset = ((off_t)random() << 32) | random();
         offset %= FILE_SIZE;

         // Generate random byte value (0-255)
         unsigned char value = random() % 256;

         // Write single byte to file at offset using pwrite()
         ssize_t written = pwrite(fd, &value, 1, offset);
         if (written != 1) {
             perror("pwrite"); // Handle pwrite error
             break;
         }

         // Read the byte back from mmap memory
         unsigned char read_val = data[offset];

         // Verify that written and read values match
         if (read_val != value) {
             fprintf(stderr, "Verification failed! Offset: 0x%llx  Written: 0x%x  Read: 0x%x\n",
                     (unsigned long long)offset, value, read_val);
             break; // Exit on mismatch
         }

         // Print success message with hex offset and values
         printf("Offset: 0x%llx  Value Written: 0x%x  Value Read: 0x%x  [OK]\n",
                (unsigned long long)offset, value, read_val);

         // Sleep 50ms to slow down loop for observation
         usleep(50000);
    }

    // Unmap the memory region before exit
    if (munmap(map, FILE_SIZE) == -1) {
        perror("munmap"); // Report munmap errors if any
    }

    // Close file descriptor
    close(fd);

    return 0;
}
