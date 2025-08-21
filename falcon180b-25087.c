//Falcon-180B DATASET v1.0 Category: CPU usage monitor ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/time.h>

#define NUM_SAMPLES 10

int main() {
    struct itimerval timer;
    timer.it_interval.tv_sec = 0;
    timer.it_interval.tv_usec = 100000; //100ms
    timer.it_value.tv_sec = 0;
    timer.it_value.tv_usec = 0;

    setitimer(ITIMER_REAL, &timer, NULL);

    int cpu_percentages[NUM_SAMPLES] = {0};
    int i = 0;

    while(1) {
        sleep(1);

        FILE *fp;
        char filename[20];
        sprintf(filename, "/proc/%d/stat", getpid());
        fp = fopen(filename, "r");

        if(fp == NULL) {
            printf("Error opening file\n");
            exit(1);
        }

        fscanf(fp, "%*s %*s %*s %*s %*s %*s %*s %*s %*s %*s %*s %*s %*s %*s %*s %*s %*s %d", &cpu_percentages[i]);
        fclose(fp);

        if(i == NUM_SAMPLES - 1) {
            i = 0;
            double avg_cpu = 0;
            for(int j = 0; j < NUM_SAMPLES; j++) {
                avg_cpu += cpu_percentages[j];
            }
            avg_cpu /= NUM_SAMPLES;
            printf("Average CPU Usage: %.2f%%\n", avg_cpu);
        } else {
            i++;
        }
    }

    return 0;
}