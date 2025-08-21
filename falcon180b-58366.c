//Falcon-180B DATASET v1.0 Category: CPU usage monitor ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <sys/time.h>
#include <sys/resource.h>
#include <unistd.h>

#define TOTAL_PROCESSORS 4

int main() {
    struct rusage usage;
    FILE *fp;
    char filename[50];
    int i, j, k;
    float percent_cpu[TOTAL_PROCESSORS];
    float total_cpu = 0.0;

    for (i = 0; i < TOTAL_PROCESSORS; i++) {
        sprintf(filename, "cpu_usage_%d.txt", i);
        fp = fopen(filename, "w");
        if (fp == NULL) {
            printf("Error: Could not create file %s\n", filename);
            exit(1);
        }
        fprintf(fp, "CPU Usage (%d)\n", i);
        fclose(fp);
    }

    while (1) {
        for (i = 0; i < TOTAL_PROCESSORS; i++) {
            getrusage(RUSAGE_SELF, &usage);
            percent_cpu[i] = (float)usage.ru_utime.tv_sec + (float)usage.ru_utime.tv_usec / 1000000.0;
            total_cpu += percent_cpu[i];
        }

        printf("CPU Usage:\n");
        for (i = 0; i < TOTAL_PROCESSORS; i++) {
            percent_cpu[i] = (percent_cpu[i] / total_cpu) * 100.0;
            printf("CPU %d: %.2f%%\n", i, percent_cpu[i]);
        }

        for (i = 0; i < TOTAL_PROCESSORS; i++) {
            fp = fopen(filename[i], "a");
            if (fp == NULL) {
                printf("Error: Could not open file %s\n", filename[i]);
                exit(1);
            }
            fprintf(fp, "%f\n", percent_cpu[i]);
            fclose(fp);
        }

        sleep(5);
    }

    return 0;
}