//Falcon-180B DATASET v1.0 Category: CPU usage monitor ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <sys/time.h>
#include <sys/resource.h>
#include <string.h>

#define BUF_SIZE 1024
#define NUM_PROCS 3

int main() {
    int i, j;
    struct rusage usage;
    FILE *fp;
    char *proc_name[NUM_PROCS] = {"proc1", "proc2", "proc3"};
    int pid[NUM_PROCS];
    int status;
    int num_procs = 0;

    // Create child processes
    for (i = 0; i < NUM_PROCS; i++) {
        pid[i] = fork();
        if (pid[i] == 0) {
            // Child process
            execlp("./child_proc", "child_proc", NULL);
        } else if (pid[i] > 0) {
            // Parent process
            num_procs++;
        } else {
            printf("Error forking.\n");
            exit(1);
        }
    }

    // Wait for child processes to finish
    for (i = 0; i < num_procs; i++) {
        waitpid(pid[i], &status, WUNTRACED);
    }

    // Get CPU usage for each process
    for (i = 0; i < num_procs; i++) {
        sprintf(proc_name[i], "proc%d", i+1);
        fp = fopen(proc_name[i], "r");
        if (fp == NULL) {
            printf("Error opening process file.\n");
            exit(1);
        }
        fclose(fp);

        if (pid[i] > 0) {
            if (getrusage(RUSAGE_CHILDREN, &usage) == -1) {
                printf("Error getting resource usage.\n");
                exit(1);
            }
            printf("CPU usage for %s: %.2f%%\n", proc_name[i], 100.0 * (double)usage.ru_utime.tv_sec + (double)usage.ru_utime.tv_usec / 1000000.0);
        }
    }

    return 0;
}