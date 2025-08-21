//Gemma-7B DATASET v1.0 Category: CPU usage monitor ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <unistd.h>
#include <time.h>

#define MAX_PROC_NUM 10

int main()
{
    int i, j, k, pid, cpu_usage_sum = 0, total_processes = 0;
    char buff[1024];
    FILE *fp;
    struct stat st;
    time_t tstart, tend, cpu_time_used;

    fp = fopen("/proc/stat", "r");
    if (fp == NULL)
    {
        perror("Error opening file");
        exit(1);
    }

    while (fgets(buff, 1024, fp) != NULL)
    {
        pid = atoi(buff);
        cpu_time_used = atoi(buff + 14) + atoi(buff + 16) + atoi(buff + 18);
        cpu_usage_sum += cpu_time_used;
        total_processes++;
    }

    fclose(fp);

    tstart = time(NULL);
    for (k = 0; k < MAX_PROC_NUM; k++)
    {
        sleep(1);
        tend = time(NULL);
        cpu_usage_sum = 0;
        fp = fopen("/proc/stat", "r");
        if (fp == NULL)
        {
            perror("Error opening file");
            exit(1);
        }

        while (fgets(buff, 1024, fp) != NULL)
        {
            pid = atoi(buff);
            cpu_time_used = atoi(buff + 14) + atoi(buff + 16) + atoi(buff + 18);
            cpu_usage_sum += cpu_time_used;
        }

        fclose(fp);
        printf("CPU usage of process %d: %.2f%%", pid, (cpu_usage_sum / (tend - tstart)) * 100);
        printf("\n");
    }

    return 0;
}