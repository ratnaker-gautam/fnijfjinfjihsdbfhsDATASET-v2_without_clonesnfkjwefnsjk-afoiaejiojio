//Gemma-7B DATASET v1.0 Category: System process viewer ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <sys/sysinfo.h>

#define MAX_PROC 256

typedef struct Process
{
    char name[20];
    int pid;
    long memory_usage;
    long cpu_usage;
} Process;

Process processes[MAX_PROC];

void fill_processes()
{
    int i = 0;
    for (i = 0; i < MAX_PROC; i++)
    {
        processes[i].name[0] = '\0';
        processes[i].pid = -1;
        processes[i].memory_usage = -1;
        processes[i].cpu_usage = -1;
    }

    FILE *fp = fopen("/proc/stat", "r");
    if (fp)
    {
        char line[256];
        while (fgets(line, 256, fp) != NULL)
        {
            char *pid_str = strchr(line, "pid");
            char *name_str = strchr(line, "comm");
            char *memory_str = strchr(line, "rss");
            char *cpu_str = strchr(line, "utime");

            int pid = atoi(pid_str + 5);
            processes[i].pid = pid;

            strcpy(processes[i].name, name_str + 6);

            long memory = atoi(memory_str + 6);
            processes[i].memory_usage = memory;

            long cpu = atoi(cpu_str + 6);
            processes[i].cpu_usage = cpu;

            i++;
        }
    }

    fclose(fp);
}

void print_processes()
{
    printf("\n");
    printf("----------------------------------------\n");
    printf("Process Information\n");
    printf("----------------------------------------\n");

    int i = 0;
    for (i = 0; processes[i].name[0] != '\0'; i++)
    {
        printf("%-20s | PID: %4d | Memory: %ld KB | CPU: %ld%% |", processes[i].name, processes[i].pid, processes[i].memory_usage, processes[i].cpu_usage);
        printf("\n");
    }

    printf("----------------------------------------\n");
}

int main()
{
    fill_processes();
    print_processes();

    return 0;
}