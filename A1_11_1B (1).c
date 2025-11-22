/*
====================================================================================
<---: Information :--->

Team member 1        : Chirantan Biswas
Member 1 Roll No     : 302411001002
Team member 2        : Gunjan Basak
Member 2 Roll No     : 302411001001
Team member 3        : Avijit Goswami
Member 3 Roll No     : 302411001005

Group No    : A1
Team No     : 11
Assignment  : 1B

Program     : Program to GET and SET environment variables using getenv() and setenv()
Input       : Custom variable names and their values as command line arguments:
              <MYVAR1> <VALUE1> <MYVAR2> <VALUE2>
              Example execution: ./A2_07_2 MY_VAR1 HelloWorld MY_VAR2 12345

Output      : Prints values of standard environment variables,
              sets and prints the values of two new environment variables.

Compilation : gcc -Wall -Wextra -o A2_07_2 A2_07_2.c
Execution   : ./A2_07_2 MY_VAR1 HelloWorld MY_VAR2 12345

====================================================================================
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(int argc, char *argv[]) {
    // List of standard environment variables to display
    const char* vars[] = { "USER", "HOME", "HOST", "ARCH", "DISPLAY", "PRINTER", "PATH" };
    int n_vars = sizeof(vars) / sizeof(vars[0]);

    printf("=== Standard Environment Variables ===\n");

    for (int i = 0; i < n_vars; i++) {
        char *value = getenv(vars[i]);
        if (value)
            printf("%-8s = %s\n", vars[i], value);
        else
            printf("%-8s is not set\n", vars[i]);
    }

    printf("\n");

    // Command line argument check (program name + 4 arguments needed)
    if (argc != 5) {
        fprintf(stderr, "Usage: %s <VAR1> <VALUE1> <VAR2> <VALUE2>\n", argv[0]);
        fprintf(stderr, "Example: %s MY_VAR1 Hello MY_VAR2 World\n", argv[0]);
        return 1;
    }

    // Retrieve variable names and values from command line
    const char *var1 = argv[1];
    const char *val1 = argv[2];
    const char *var2 = argv[3];
    const char *val2 = argv[4];

    // Avoid overwriting system environment variables
    for (int i = 0; i < n_vars; i++) {
        if (strcmp(var1, vars[i]) == 0 || strcmp(var2, vars[i]) == 0) {
            fprintf(stderr, "Error: Do not modify system environment variables like %s.\n", vars[i]);
            return 1;
        }
    }

    // Set the first custom environment variable
    if (setenv(var1, val1, 1) != 0) {
        perror("setenv (var1) failed");
        return 1;
    }

    // Set the second custom environment variable
    if (setenv(var2, val2, 1) != 0) {
        perror("setenv (var2) failed");
        return 1;
    }

    printf("=== Custom Environment Variables Set ===\n");

    char *set_val1 = getenv(var1);
    char *set_val2 = getenv(var2);

    if (set_val1)
        printf("%-8s = %s\n", var1, set_val1);
    else
        printf("%-8s could not be retrieved\n", var1);

    if (set_val2)
        printf("%-8s = %s\n", var2, set_val2);
    else
        printf("%-8s could not be retrieved\n", var2);

    return 0;
}
