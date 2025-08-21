//Gemma-7B DATASET v1.0 Category: System process viewer ; Style: multivariable
#include <stdio.h>
#include <sys/sysinfo.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

#define MAX_PROC_NUM 256

typedef struct Process {
    char name[256];
    int pid;
    long uptime;
    long memory_usage;
    long cpu_usage;
} Process;

Process processes[MAX_PROC_NUM];

void update_processes() {
    int i = 0;
    for (i = 0; i < MAX_PROC_NUM; i++) {
        processes[i].name[0] = '\0';
        processes[i].pid = -1;
        processes[i].uptime = -1;
        processes[i].memory_usage = -1;
        processes[i].cpu_usage = -1;
    }

    int sysinfo_ret = sysinfo(&processes[0]);
    if (sysinfo_ret) {
        perror("sysinfo");
    }

    FILE *fp = fopen("/proc/pid/status", "r");
    if (fp) {
        char line[256];
        while (fgets(line, 256, fp) != NULL) {
            char *proc_name = strchr(line, ':') + 1;
            int proc_pid = atoi(proc_name);

            int i = 0;
            for (i = 0; i < MAX_PROC_NUM; i++) {
                if (processes[i].pid == proc_pid) {
                    strcpy(processes[i].name, proc_name);
                    processes[i].uptime = atoll(strchr(line, 'u') + 1);
                    processes[i].memory_usage = atol(strchr(line, 'm') + 1);
                    processes[i].cpu_usage = atol(strchr(line, 'c') + 1);
                }
            }
        }
        fclose(fp);
    }
}

int main() {
    update_processes();

    printf("Process List:\n");
    printf("----------------------------------------\n");
    printf("  Name  | PID | Uptime | Memory | CPU Usage |\n");
    printf("----------------------------------------\n");

    int i = 0;
    for (i = 0; i < MAX_PROC_NUM; i++) {
        if (processes[i].name[0] != '\0') {
            printf("%-10s | %4d | %8ld | %8ld | %8ld |\n", processes[i].name, processes[i].pid, processes[i].uptime, processes[i].memory_usage, processes[i].cpu_usage);
        }
    }

    return 0;
}