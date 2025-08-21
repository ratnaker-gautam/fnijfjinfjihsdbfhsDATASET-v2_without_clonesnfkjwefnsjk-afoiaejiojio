//Gemma-7B DATASET v1.0 Category: System process viewer ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/stat.h>
#include <sys/ipc.h>

int main() {
    system("clear");
    printf("------------------------------------------------------------------------\n");
    printf("Process Viewer v1.0\n");
    printf("------------------------------------------------------------------------\n");

    int pid_array[100];
    int process_count = 0;

    // Get all process IDs
    while (fork() != 0) {
        pid_array[process_count++] = getpid();
    }

    // Print process information
    for (int i = 0; i < process_count; i++) {
        char process_name[256];
        int status;
        struct stat buffer;

        // Get process name
        sprintf(process_name, "/proc/%d/exe", pid_array[i]);
        readlink(process_name, process_name, sizeof(process_name));

        // Get process status
        wait(&status);

        // Get process memory usage
        stat(process_name, &buffer);
        int memory_usage = buffer.st_size;

        // Print process information
        printf("Process ID: %d\n", pid_array[i]);
        printf("Process Name: %s\n", process_name);
        printf("Process Status: ");
        if (WIFEXITED(status)) {
            printf("Exited\n");
        } else if (WIFSIGNALED(status)) {
            printf("Terminated by signal %d\n", WTERMSIG(status));
        } else {
            printf("Running\n");
        }
        printf("Process Memory Usage: %d KB\n", memory_usage / 1024);
        printf("\n");
    }

    return 0;
}