//Falcon-180B DATASET v1.0 Category: CPU usage monitor ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <string.h>
#include <time.h>

#define CPU_USAGE_FILE "/proc/stat"
#define CPU_USAGE_LINE_START "cpu "
#define CPU_USAGE_LINE_END " "

int main() {
    FILE *fp;
    char line[1024];
    char *token;
    int total_cpu_time = 0, prev_total_cpu_time = 0, cpu_time;
    float cpu_usage;
    time_t start_time, end_time;

    time(&start_time);

    if ((fp = fopen(CPU_USAGE_FILE, "r")) == NULL) {
        printf("Error: Could not open %s.\n", CPU_USAGE_FILE);
        exit(1);
    }

    while (fgets(line, sizeof(line), fp)!= NULL) {
        if (strncmp(line, CPU_USAGE_LINE_START, strlen(CPU_USAGE_LINE_START)) == 0) {
            token = strtok(line, " ");
            while (token!= NULL) {
                if (strncmp(token, "cpu", strlen("cpu")) == 0) {
                    cpu_time = atoi(token + strlen("cpu"));
                    total_cpu_time += cpu_time;
                }
                token = strtok(NULL, " ");
            }
        }
    }

    fclose(fp);

    time(&end_time);

    cpu_usage = (float) ((total_cpu_time - prev_total_cpu_time) / (end_time - start_time)) * 100;

    printf("CPU Usage: %.2f%%\n", cpu_usage);

    return 0;
}