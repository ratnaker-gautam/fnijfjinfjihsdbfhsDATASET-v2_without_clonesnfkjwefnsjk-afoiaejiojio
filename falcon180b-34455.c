//Falcon-180B DATASET v1.0 Category: CPU usage monitor ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <sys/resource.h>

#define TOTAL_CPU_CORES 4
#define SLEEP_SEC 1
#define SLEEP_NSEC 0

int main() {
    struct rusage usage;
    int i, j;
    pid_t pid;
    double total_cpu_usage = 0.0;

    printf("In a post-apocalyptic world, where resources are scarce and every second counts,\n");
    printf("monitoring CPU usage becomes crucial for survival.\n\n");

    for (i = 0; i < TOTAL_CPU_CORES; i++) {
        if ((pid = fork()) == 0) {
            /* Child process */
            for (j = 0; j < 10; j++) {
                /* Simulate some CPU-intensive task */
                int k = 0;
                while (k < 1000000) {
                    k++;
                }
            }
            exit(0);
        } else {
            /* Parent process */
            wait(NULL);
        }
    }

    while (1) {
        if (getrusage(RUSAGE_SELF, &usage) == -1) {
            perror("getrusage");
            exit(EXIT_FAILURE);
        }

        total_cpu_usage = (double) usage.ru_utime.tv_sec + (double) usage.ru_utime.tv_usec / 1000000.0;

        printf("\rCPU Usage: %.2f%%", total_cpu_usage / TOTAL_CPU_CORES * 100);
        fflush(stdout);

        sleep(SLEEP_SEC, SLEEP_NSEC);
    }

    return 0;
}