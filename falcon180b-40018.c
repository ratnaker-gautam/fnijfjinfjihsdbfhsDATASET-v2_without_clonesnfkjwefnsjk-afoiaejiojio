//Falcon-180B DATASET v1.0 Category: CPU usage monitor ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <sys/time.h>
#include <sys/resource.h>
#include <unistd.h>

#define INTERVAL 2

int main() {
    struct rusage usage;
    int i, j;
    double cpu_percent;

    while (1) {
        if (getrusage(RUSAGE_SELF, &usage) == -1) {
            perror("getrusage");
            exit(EXIT_FAILURE);
        }
        sleep(INTERVAL);

        printf("\033[2J\033[1;1H"); // clear screen and move cursor to top left corner

        printf("CPU Usage Monitor\n");
        printf("===================\n");
        printf("Interval: %d seconds\n", INTERVAL);
        printf("Press Ctrl+C to exit\n\n");

        for (i = 0; i < 50; i++) {
            for (j = 0; j < 80; j++) {
                if (i == 0 || i == 49 || j == 0 || j == 79)
                    printf("\033[41m\033[2A\033[K"); // red border
                else if (i == 24 && j == 40)
                    printf("\033[42m\033[2A\033[K"); // green heart
                else
                    printf(" ");
            }
        }

        cpu_percent = (double)usage.ru_utime.tv_sec + (double)usage.ru_utime.tv_usec / 1000000.0;
        cpu_percent /= (double)INTERVAL;
        cpu_percent *= 100.0;

        printf("\033[2A\033[K"); // move cursor up one line and clear line
        printf("CPU Usage: %.2f%%\n", cpu_percent);

        fflush(stdout);
    }

    return 0;
}