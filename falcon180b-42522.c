//Falcon-180B DATASET v1.0 Category: CPU usage monitor ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/time.h>
#include <sys/resource.h>

#define DELTA_TIME 1 // Interval for CPU usage monitoring in seconds
#define NUM_PROCESSES 5 // Number of processes to monitor

int main() {
    int i, j, status;
    pid_t pids[NUM_PROCESSES];
    struct rusage usage;

    // Get the PIDs of the processes to monitor
    for (i = 0; i < NUM_PROCESSES; i++) {
        pids[i] = fork();
        if (pids[i] == 0) {
            // Child process
            execlp("sleep", "sleep", "1", NULL);
            exit(1);
        }
    }

    // Monitor CPU usage
    while (1) {
        for (i = 0; i < NUM_PROCESSES; i++) {
            status = waitpid(pids[i], &usage, WUNTRACED);
            if (status == -1) {
                perror("waitpid");
                exit(1);
            } else if (status == 0) {
                // Child process has exited, replace with a new one
                pids[i] = fork();
                if (pids[i] == 0) {
                    execlp("sleep", "sleep", "1", NULL);
                    exit(1);
                }
            } else {
                // Child process is still running, get CPU usage
                getrusage(RUSAGE_CHILDREN, &usage);
                printf("Process %d CPU usage: %ld%%\n", i+1, usage.ru_utime.tv_sec*100+usage.ru_utime.tv_usec/1000000);
            }
        }
        sleep(DELTA_TIME);
    }

    return 0;
}