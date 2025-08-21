//Falcon-180B DATASET v1.0 Category: CPU usage monitor ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <sys/ioctl.h>
#include <sys/wait.h>
#include <signal.h>
#include <string.h>

#define MAX_PROCESSES 100
#define BUFFER_SIZE 1024

typedef struct {
    char name[64];
    pid_t pid;
    float cpu_usage;
} process_t;

void read_processes(process_t* processes, int num_processes) {
    char proc_file[128];
    FILE* fp;
    char line[BUFFER_SIZE];
    pid_t pid;
    float cpu_usage;

    for (int i = 0; i < num_processes; i++) {
        sprintf(proc_file, "/proc/%d/stat", processes[i].pid);
        fp = fopen(proc_file, "r");
        if (fp == NULL) {
            continue;
        }
        fgets(line, BUFFER_SIZE, fp);
        fclose(fp);
        sscanf(line, "%*s %*s %*s %*s %*s %*s %*s %*s %*s %*s %*s %*s %*s %d %*s %*s %*s %*s %d", &pid, &cpu_usage);
        if (pid == processes[i].pid) {
            processes[i].cpu_usage = cpu_usage;
        }
    }
}

void print_processes(process_t* processes, int num_processes) {
    for (int i = 0; i < num_processes; i++) {
        printf("%-20s %-10.2f%%\n", processes[i].name, processes[i].cpu_usage);
    }
}

void monitor_processes(process_t* processes, int num_processes) {
    while (1) {
        read_processes(processes, num_processes);
        print_processes(processes, num_processes);
        sleep(1);
    }
}

int main() {
    process_t processes[MAX_PROCESSES];
    int num_processes = 0;
    pid_t pid;

    while (num_processes < MAX_PROCESSES) {
        pid = fork();
        if (pid == -1) {
            perror("fork");
            exit(1);
        } else if (pid == 0) {
            break;
        } else {
            processes[num_processes].pid = pid;
            num_processes++;
        }
    }

    signal(SIGINT, SIG_IGN);
    signal(SIGQUIT, SIG_IGN);
    signal(SIGTERM, SIG_IGN);

    monitor_processes(processes, num_processes);

    return 0;
}