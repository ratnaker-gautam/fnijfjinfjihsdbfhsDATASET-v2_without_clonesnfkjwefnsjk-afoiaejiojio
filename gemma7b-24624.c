//Gemma-7B DATASET v1.0 Category: CPU usage monitor ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/stat.h>
#include <string.h>
#include <time.h>

#define MAX_PROC_NUM 10

typedef struct Proc {
    char name[256];
    int pid;
    long uptime;
    double cpu_usage;
} Proc;

int main()
{
    int i, j, k;
    Proc processes[MAX_PROC_NUM];
    FILE *fp;
    char line[256];
    long total_uptime = 0;
    double total_cpu_usage = 0;

    for (i = 0; i < MAX_PROC_NUM; i++)
    {
        processes[i].name[0] = '\0';
        processes[i].pid = -1;
        processes[i].uptime = 0;
        processes[i].cpu_usage = 0.0;
    }

    fp = fopen("/proc/stat", "r");
    if (fp == NULL)
    {
        perror("Error opening proc/stat");
        exit(1);
    }

    while (fgets(line, 256, fp) != NULL)
    {
        char *proc_name = strchr(line, " ");
        int pid = atoi(strchr(proc_name, " ") + 1);
        long uptime = atol(strchr(strchr(line, " ") + 1, ":") + 1);
        long cpu_usage = atol(strchr(strchr(line, " ") + 1, "%") - 1);

        for (i = 0; i < MAX_PROC_NUM; i++)
        {
            if (processes[i].pid == pid)
            {
                processes[i].uptime = uptime;
                processes[i].cpu_usage = (double)cpu_usage;
            }
        }

        total_uptime += uptime;
        total_cpu_usage += (double)cpu_usage;
    }

    fclose(fp);

    for (i = 0; i < MAX_PROC_NUM; i++)
    {
        printf("%s (PID: %d) has been up for %ld seconds and has used %.2f%% of CPU time\n", processes[i].name, processes[i].pid, processes[i].uptime, processes[i].cpu_usage);
    }

    printf("Total uptime: %ld seconds\n", total_uptime);
    printf("Total CPU usage: %.2f%%\n", (total_cpu_usage * 100.0) / total_uptime);

    return 0;
}