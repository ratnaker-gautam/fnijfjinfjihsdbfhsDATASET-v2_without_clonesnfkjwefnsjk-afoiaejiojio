//Falcon-180B DATASET v1.0 Category: CPU usage monitor ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <sys/time.h>
#include <unistd.h>

#define PROCESS_COUNT 5

int main() {
    int i, j, k;
    struct timeval start_time, end_time, diff;
    double cpu_percentage[PROCESS_COUNT];
    char process_name[PROCESS_COUNT][20];
    pid_t pid[PROCESS_COUNT];

    // Get the process IDs and names
    for (i = 0; i < PROCESS_COUNT; i++) {
        pid[i] = fork();
        if (pid[i] == 0) {
            sprintf(process_name[i], "process_%d", i);
            execlp(process_name[i], process_name[i], NULL);
        } else {
            wait(NULL);
        }
    }

    // Monitor CPU usage
    while (1) {
        for (i = 0; i < PROCESS_COUNT; i++) {
            gettimeofday(&start_time, NULL);
            waitpid(pid[i], NULL, WNOHANG);
            gettimeofday(&end_time, NULL);

            if (end_time.tv_sec - start_time.tv_sec > 0) {
                diff.tv_sec = end_time.tv_sec - start_time.tv_sec;
                diff.tv_usec = end_time.tv_usec - start_time.tv_usec;
            } else {
                diff.tv_sec = 0;
                diff.tv_usec = 0;
            }

            cpu_percentage[i] = (double)diff.tv_usec / 1000000 * 100;
        }

        for (i = 0; i < PROCESS_COUNT; i++) {
            printf("Process %s: %.2f%%\n", process_name[i], cpu_percentage[i]);
        }

        sleep(1);
    }

    return 0;
}