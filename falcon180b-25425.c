//Falcon-180B DATASET v1.0 Category: CPU usage monitor ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <sys/time.h>
#include <sys/resource.h>
#include <unistd.h>

#define MAX_PROCESSES 1024
#define DELAY_TIME 1

struct process {
    int pid;
    char name[16];
    float cpu_usage;
};

void update_cpu_usage(struct process *processes, int num_processes) {
    FILE *file;
    char line[1024];
    int i;

    file = fopen("/proc/stat", "r");
    if (file == NULL) {
        printf("Error opening /proc/stat\n");
        return;
    }

    fgets(line, sizeof(line), file); // skip header
    for (i = 0; i < num_processes; i++) {
        sprintf(line, "/proc/%d/stat", processes[i].pid);
        file = fopen(line, "r");
        if (file == NULL) {
            printf("Error opening /proc/%d/stat\n", processes[i].pid);
            continue;
        }

        fgets(line, sizeof(line), file);
        sscanf(line, "%*s %*s %*s %*s %*s %*s %*s %*s %*s %*s %*s %*s %*s %*s %*s %d", &processes[i].cpu_usage);
        fclose(file);
    }

    fclose(file);
}

void print_processes(struct process *processes, int num_processes) {
    int i;

    for (i = 0; i < num_processes; i++) {
        printf("%-8d %-16s %.2f%%\n", processes[i].pid, processes[i].name, processes[i].cpu_usage);
    }
}

int main(int argc, char **argv) {
    int num_processes = 0;
    struct process *processes = malloc(MAX_PROCESSES * sizeof(struct process));
    char name[16];

    if (processes == NULL) {
        printf("Error allocating memory\n");
        return 1;
    }

    while (num_processes < MAX_PROCESSES) {
        int pid = fork();

        if (pid == 0) {
            sprintf(name, "process_%d", getpid());
            execlp("sleep", "sleep", "1", NULL);
        } else if (pid > 0) {
            processes[num_processes].pid = pid;
            sprintf(processes[num_processes].name, "process_%d", pid);
            num_processes++;
        } else {
            printf("Error forking\n");
        }

        usleep(DELAY_TIME * 1000);
    }

    while (1) {
        update_cpu_usage(processes, num_processes);
        print_processes(processes, num_processes);

        usleep(500000);
    }

    return 0;
}