//Falcon-180B DATASET v1.0 Category: System administration ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

#define MAX_LINE_LENGTH 1024

int main() {
    int num_processes = 0;
    int child_pid;
    int status;
    char line[MAX_LINE_LENGTH];

    // Read in the number of processes to run
    printf("Enter the number of processes to run: ");
    if (fgets(line, MAX_LINE_LENGTH, stdin) == NULL) {
        printf("Error: could not read input.\n");
        return 1;
    }
    num_processes = atoi(line);

    // Create child processes
    for (int i = 0; i < num_processes; i++) {
        child_pid = fork();
        if (child_pid == 0) {
            // Child process
            printf("Child process %d started.\n", getpid());
            if (i == 0) {
                // First child process runs a command
                printf("Child process 1 running command: ");
                if (fgets(line, MAX_LINE_LENGTH, stdin) == NULL) {
                    printf("Error: could not read input.\n");
                    return 1;
                }
                system(line);
            } else {
                // Other child processes do nothing and exit
                printf("Child process %d doing nothing and exiting.\n", getpid());
            }
            exit(0);
        } else if (child_pid > 0) {
            // Parent process
            printf("Parent process waiting for child process %d to finish.\n", child_pid);
            waitpid(child_pid, &status, 0);
        } else {
            // Error
            printf("Error: could not create child process.\n");
            return 1;
        }
    }

    return 0;
}