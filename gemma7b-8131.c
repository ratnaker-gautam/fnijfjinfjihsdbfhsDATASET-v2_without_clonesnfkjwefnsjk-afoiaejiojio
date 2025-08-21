//Gemma-7B DATASET v1.0 Category: System process viewer ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <sys/sysinfo.h>

#define MAX_PROC_NUM 64

typedef struct Process
{
    char name[20];
    int pid;
    int cpu_usage;
    int memory_usage;
} Process;

Process processes[MAX_PROC_NUM];

void fill_processes()
{
    int i = 0;
    for (i = 0; i < MAX_PROC_NUM; i++)
    {
        processes[i].name[0] = '\0';
        processes[i].pid = -1;
        processes[i].cpu_usage = 0;
        processes[i].memory_usage = 0;
    }
}

void display_processes()
{
    int i = 0;
    printf("   | Process | PID | CPU Usage | Memory Usage |\n");
    printf("--------------------------------------------\n");
    for (i = 0; i < MAX_PROC_NUM; i++)
    {
        if (processes[i].name[0] != '\0')
        {
            printf("   | %s | %d | %d%% | %d KB |\n", processes[i].name, processes[i].pid, processes[i].cpu_usage, processes[i].memory_usage);
        }
    }
    printf("\n");
}

int main()
{
    fill_processes();
    display_processes();

    return 0;
}