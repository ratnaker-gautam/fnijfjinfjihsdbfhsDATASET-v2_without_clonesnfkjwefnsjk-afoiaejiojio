//Falcon-180B DATASET v1.0 Category: CPU usage monitor ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <sys/time.h>
#include <sys/resource.h>

#define MAX_PROCESSES 100

struct process {
    pid_t pid;
    char name[32];
    float cpu_usage;
};

void get_process_info(struct process* processes, int num_processes) {
    FILE* fp;
    char line[1024];
    char* token;
    pid_t pid;
    float cpu_usage;

    fp = fopen("/proc/stat", "r");
    if (fp == NULL) {
        printf("Error: could not open /proc/stat\n");
        exit(1);
    }

    for (int i = 0; i < num_processes; i++) {
        fprintf(fp, "cpu %d\n", getpid());
        fflush(fp);
        fgets(line, sizeof(line), fp);
        sscanf(line, "cpu %d %f", &pid, &cpu_usage);

        if (pid > 0) {
            strncpy(processes[i].name, (char*) malloc(32), 31);
            sprintf(processes[i].name, "%d", pid);
            processes[i].pid = pid;
            processes[i].cpu_usage = cpu_usage;
        }
    }

    fclose(fp);
}

int main() {
    int num_processes = 0;
    struct process processes[MAX_PROCESSES];

    printf("Enter the number of processes to monitor (max %d): ", MAX_PROCESSES);
    scanf("%d", &num_processes);

    for (int i = 0; i < num_processes; i++) {
        printf("Enter process ID %d: ", i+1);
        scanf("%d", &processes[i].pid);
    }

    get_process_info(processes, num_processes);

    printf("\nProcess ID\tName\tCPU Usage\n");
    for (int i = 0; i < num_processes; i++) {
        printf("%d\t%s\t%.2f%%\n", processes[i].pid, processes[i].name, processes[i].cpu_usage);
    }

    return 0;
}