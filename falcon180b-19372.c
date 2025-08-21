//Falcon-180B DATASET v1.0 Category: CPU usage monitor ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/time.h>
#include <sys/resource.h>

#define MAX_PROCESSES 1024
#define SLEEP_INTERVAL 5

struct process_info {
    pid_t pid;
    char name[16];
    int cpu_percent;
};

int get_process_info(struct process_info *processes, int count) {
    FILE *fp;
    char line[1024];
    char *token;
    int i = 0;

    fp = fopen("/proc/stat", "r");
    if (fp == NULL) {
        printf("Error opening /proc/stat\n");
        return -1;
    }

    while (fgets(line, sizeof(line), fp)!= NULL) {
        if (i >= count) {
            break;
        }

        token = strtok(line, " ");
        if (token == NULL) {
            continue;
        }

        processes[i].pid = atoi(token);
        sprintf(processes[i].name, "Process %d", processes[i].pid);

        token = strtok(NULL, " ");
        if (token == NULL) {
            continue;
        }

        processes[i].cpu_percent = atoi(token);
        i++;
    }

    fclose(fp);
    return i;
}

void print_process_info(struct process_info *processes, int count) {
    for (int i = 0; i < count; i++) {
        printf("%-10s %-20s %5d%%\n", processes[i].name, "", processes[i].cpu_percent);
    }
}

int main() {
    struct process_info processes[MAX_PROCESSES];
    int count;

    while (1) {
        count = get_process_info(processes, MAX_PROCESSES);
        print_process_info(processes, count);

        sleep(SLEEP_INTERVAL);
    }

    return 0;
}