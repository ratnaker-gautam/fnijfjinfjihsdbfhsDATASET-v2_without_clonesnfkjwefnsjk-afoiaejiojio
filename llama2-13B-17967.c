//LLAMA2-13B DATASET v1.0 Category: System administration ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

#define MAX_PROCESS_NAME_LEN 256
#define MAX_ARGS 64

// Structure to hold information about a process
typedef struct {
    char *name;
    char *args[MAX_ARGS];
    pid_t pid;
} process_t;

// Function to create a new process
process_t *create_process(char *name, char *args[], int wait_status) {
    // Create a new process
    pid_t pid = fork();

    // If the fork failed, print an error message and return NULL
    if (pid < 0) {
        perror("fork failed");
        return NULL;
    }

    // If the parent process, print the new process ID and return the process struct
    if (pid > 0) {
        printf("New process ID: %d\n", pid);
        return (process_t *) malloc(sizeof(process_t));
    }

    // If the child process, execute the command and wait for it to finish
    else {
        // Set the command to execute
        char *command[] = {name, NULL};

        // Execute the command
        execv(name, command);

        // If the execute failed, print an error message and exit
        if (wait_status == WEXITED) {
            perror("execv failed");
            exit(EXIT_FAILURE);
        }

        // Wait for the command to finish
        wait(NULL);
    }

    return NULL;
}

int main(int argc, char *argv[]) {
    // Check the number of command-line arguments
    if (argc < 2) {
        printf("Usage: %s <command> [args]\n", argv[0]);
        return 1;
    }

    // Create a new process
    process_t *process = create_process(argv[1], argv + 2, WEXITED);

    // If the process creation failed, print an error message and exit
    if (process == NULL) {
        perror("create_process failed");
        return 1;
    }

    // Print the process ID and wait for it to finish
    printf("Process ID: %d\n", process->pid);
    wait(NULL);

    // Free the process struct
    free(process);

    return 0;
}