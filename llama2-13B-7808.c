//LLAMA2-13B DATASET v1.0 Category: System administration ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <sys/wait.h>
#include <unistd.h>

#define MIN_PROCESS_COUNT 3
#define MAX_PROCESS_COUNT 10
#define PROCESS_NAME "sysadmin"

struct process_stats {
    int pid;
    int status;
    int runtime;
};

int main(void) {
    // Initialize process statistics
    struct process_stats processes[MAX_PROCESS_COUNT];
    int i;

    // Spawn processes
    for (i = 0; i < MIN_PROCESS_COUNT; i++) {
        int pid = fork();
        if (pid < 0) {
            perror("fork failed");
            exit(1);
        } else if (pid == 0) {
            // Child process
            printf("Child process %d started\n", getpid());
            sleep(1);
            exit(0);
        } else {
            // Parent process
            processes[i].pid = pid;
            processes[i].status = WEXITED;
            processes[i].runtime = 0;
        }
    }

    // Wait for processes to finish
    for (i = 0; i < MIN_PROCESS_COUNT; i++) {
        wait(NULL);
        processes[i].runtime += 1;
    }

    // Print process statistics
    for (i = 0; i < MIN_PROCESS_COUNT; i++) {
        printf("%d (%d): %d seconds\n", processes[i].pid, processes[i].status, processes[i].runtime);
    }

    return 0;
}