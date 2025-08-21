//Falcon-180B DATASET v1.0 Category: CPU usage monitor ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <sys/time.h>
#include <unistd.h>
#include <math.h>

#define MAX_CPU_USAGE 100
#define MAX_PROCESS_NAME_LENGTH 20

struct process {
    pid_t pid;
    char name[MAX_PROCESS_NAME_LENGTH];
    float cpu_usage;
};

void get_process_list(struct process *process_list, int *num_processes) {
    FILE *fp;
    char line[1024];
    char *token;
    int count = 0;

    fp = fopen("/proc/stat", "r");
    if (fp == NULL) {
        printf("Error: Could not open /proc/stat\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), fp)!= NULL) {
        if (strncmp(line, "cpu ", 4) == 0) {
            token = strtok(line, " ");
            while (token!= NULL) {
                if (count >= MAX_CPU_USAGE) {
                    break;
                }
                process_list[count].cpu_usage = atof(token);
                count++;
                token = strtok(NULL, " ");
            }
        }
    }

    fclose(fp);

    *num_processes = count;
}

void get_process_names(struct process *process_list, int num_processes) {
    FILE *fp;
    char line[1024];
    char *token;
    int count = 0;

    fp = fopen("/proc/self/status", "r");
    if (fp == NULL) {
        printf("Error: Could not open /proc/self/status\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), fp)!= NULL) {
        if (strncmp(line, "Name:", 5) == 0) {
            token = strtok(line, ":");
            strcpy(process_list[count].name, token);
            count++;
        }
    }

    fclose(fp);
}

void print_cpu_usage(struct process *process_list, int num_processes) {
    printf("Process\tCPU Usage\n");
    for (int i = 0; i < num_processes; i++) {
        printf("%-20s\t%5.2f%%\n", process_list[i].name, process_list[i].cpu_usage);
    }
}

int main() {
    struct process process_list[MAX_CPU_USAGE];
    int num_processes = 0;

    get_process_list(process_list, &num_processes);
    get_process_names(process_list, num_processes);
    print_cpu_usage(process_list, num_processes);

    return 0;
}