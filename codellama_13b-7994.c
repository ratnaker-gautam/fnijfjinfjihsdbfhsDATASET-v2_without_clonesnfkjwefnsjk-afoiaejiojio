//Code Llama-13B DATASET v1.0 Category: RAM usage monitor ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/time.h>
#include <sys/resource.h>

int main() {
    pid_t pid;
    int status;
    struct rusage usage;

    // Get the current process ID
    pid = getpid();

    // Get the current CPU and memory usage
    getrusage(RUSAGE_SELF, &usage);

    // Print the current CPU and memory usage
    printf("CPU usage: %d\n", usage.ru_utime.tv_sec);
    printf("Memory usage: %d\n", usage.ru_maxrss);

    // Fork a new process
    pid = fork();

    // Check if the fork was successful
    if (pid < 0) {
        perror("fork");
        exit(EXIT_FAILURE);
    }

    // In the child process, sleep for 10 seconds
    if (pid == 0) {
        sleep(10);
        exit(EXIT_SUCCESS);
    }

    // In the parent process, wait for the child process to finish
    waitpid(pid, &status, 0);

    // Get the new CPU and memory usage
    getrusage(RUSAGE_SELF, &usage);

    // Print the new CPU and memory usage
    printf("New CPU usage: %d\n", usage.ru_utime.tv_sec);
    printf("New memory usage: %d\n", usage.ru_maxrss);

    return 0;
}