//LLAMA2-13B DATASET v1.0 Category: System administration ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>
#include <sys/sysinfo.h>
#include <math.h>

#define MAX_PROCESS_COUNT 10
#define MAX_MEMORY 1024

struct process_info {
    int pid;
    int memory_used;
};

void print_memory_usage(struct process_info *processes, int count) {
    double total_memory_used = 0;
    double average_memory_used = 0;

    for (int i = 0; i < count; i++) {
        total_memory_used += processes[i].memory_used;
    }

    average_memory_used = total_memory_used / count;

    printf("Total Memory Used: %f MB\n", total_memory_used / 1024);
    printf("Average Memory Used: %f MB\n", average_memory_used / 1024);
}

int main() {
    int pid, status;
    char command[100];
    struct process_info processes[MAX_PROCESS_COUNT];
    int count = 0;

    // Example 1: List all running processes
    printf("Listing all running processes...\n");
    pid = fork();
    if (pid < 0) {
        perror("fork failed");
        exit(EXIT_FAILURE);
    }

    if (pid == 0) {
        // Child process
        while (1) {
            printf("Parent process PID: %d\n", getppid());
            sleep(1);
        }
    } else {
        // Parent process
        while (1) {
            printf("Child process PID: %d\n", getpid());
            wait(&status);
        }
    }

    // Example 2: Kill a process
    printf("Killing process with PID %d...\n", getpid());
    kill(getpid(), SIGKILL);

    // Example 3: Create a new process
    printf("Creating a new process...\n");
    if (fork() == 0) {
        // Child process
        sleep(1);
        printf("Hello from child process %d\n", getpid());
        exit(EXIT_SUCCESS);
    }

    // Example 4: Get process memory usage
    printf("Getting process memory usage...\n");
    for (int i = 0; i < MAX_PROCESS_COUNT; i++) {
        processes[i].pid = fork();
        if (processes[i].pid < 0) {
            perror("fork failed");
            exit(EXIT_FAILURE);
        }

        if (processes[i].pid == 0) {
            // Child process
            while (1) {
                printf("Parent process PID: %d\n", getppid());
                sleep(1);
            }
        } else {
            // Parent process
            wait(&status);
        }

        // Get memory usage of child process
        char *cmd = "top -b -n 1";
        system(cmd);
        char *line = strtok(cmd, " ");
        int memory_used = atoi(line + 1);
        processes[i].memory_used = memory_used;
    }

    print_memory_usage(processes, count);

    return 0;
}