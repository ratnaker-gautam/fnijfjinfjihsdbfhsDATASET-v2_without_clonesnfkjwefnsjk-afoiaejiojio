//Falcon-180B DATASET v1.0 Category: CPU usage monitor ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <sys/time.h>
#include <sys/resource.h>
#include <unistd.h>

#define INTERVAL 10
#define MAX_PROCESSES 1024

struct process {
    pid_t pid;
    char name[16];
    int cpu_usage;
};

int get_cpu_usage(pid_t pid, float *cpu_percentage) {
    struct rusage usage;
    if (getrusage(RUSAGE_CHILDREN, &usage) == -1) {
        perror("getrusage");
        return -1;
    }
    float total_time = (float)usage.ru_utime.tv_sec + (float)usage.ru_utime.tv_usec / 1000000.0;
    float process_time = (float)usage.ru_utime.tv_sec + (float)usage.ru_utime.tv_usec / 1000000.0;
    *cpu_percentage = (process_time / total_time) * 100;
    return 0;
}

int get_process_info(int num_processes, struct process *processes) {
    FILE *fp;
    char line[1024];
    char *token;
    fp = fopen("/proc/self/status", "r");
    if (fp == NULL) {
        perror("fopen");
        return -1;
    }
    int count = 0;
    while (fgets(line, sizeof(line), fp)!= NULL) {
        token = strtok(line, " ");
        if (token == NULL)
            continue;
        if (strcmp(token, "Name:") == 0) {
            strcpy(processes[count].name, token + 6);
        } else if (strcmp(token, "State:") == 0) {
            if (strcmp(token + 7, "R") == 0) {
                processes[count].cpu_usage = 0;
            }
        }
        count++;
        if (count >= num_processes)
            break;
    }
    fclose(fp);
    return 0;
}

int main() {
    int num_processes = 0;
    struct process processes[MAX_PROCESSES];
    while (num_processes < MAX_PROCESSES) {
        pid_t pid = fork();
        if (pid == 0) {
            execlp("sleep", "sleep", "1", NULL);
            perror("execlp");
            exit(1);
        } else if (pid < 0) {
            perror("fork");
            exit(1);
        }
        num_processes++;
    }
    while (1) {
        sleep(INTERVAL);
        for (int i = 0; i < num_processes; i++) {
            float cpu_percentage;
            if (get_cpu_usage(processes[i].pid, &cpu_percentage) == 0) {
                printf("Process %s is using %.2f%% CPU\n", processes[i].name, cpu_percentage);
            }
        }
    }
    return 0;
}