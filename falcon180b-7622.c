//Falcon-180B DATASET v1.0 Category: RAM usage monitor ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/statvfs.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/time.h>
#include <sys/resource.h>
#include <sys/wait.h>
#include <signal.h>

#define MAX_PROCESSES 1000
#define MAX_PROCESS_NAME_LENGTH 100

typedef struct {
    int pid;
    char name[MAX_PROCESS_NAME_LENGTH];
    int memory_usage;
} Process;

void get_process_info(Process *process, int pid) {
    char path[50];
    sprintf(path, "/proc/%d/status", pid);

    FILE *fp = fopen(path, "r");
    if (fp == NULL) {
        strcpy(process->name, "Unknown");
        process->memory_usage = 0;
        return;
    }

    char line[256];
    while (fgets(line, sizeof(line), fp)!= NULL) {
        if (strncmp(line, "Name:", 5) == 0) {
            sscanf(&line[6], "%[^\n]", process->name);
        } else if (strncmp(line, "VmSize:", 8) == 0) {
            sscanf(&line[9], "%d", &process->memory_usage);
        }
    }

    fclose(fp);
}

int compare_processes(const void *a, const void *b) {
    return (*(Process *)b).memory_usage - (*(Process *)a).memory_usage;
}

void print_process_info(Process *process, int num_processes) {
    printf("%-10s %-30s %10d KB\n", "PID", "Name", process->memory_usage);
}

int main() {
    int num_processes = 0;
    Process processes[MAX_PROCESSES];

    while (num_processes < MAX_PROCESSES) {
        int pid = fork();

        if (pid == 0) {
            execlp("ps", "ps", "aux", NULL);
            exit(1);
        } else if (pid > 0) {
            int status;
            waitpid(pid, &status, 0);

            get_process_info(&processes[num_processes], pid);
            num_processes++;
        } else {
            printf("Error: Failed to fork\n");
        }
    }

    qsort(processes, num_processes, sizeof(Process), compare_processes);

    for (int i = 0; i < num_processes; i++) {
        print_process_info(&processes[i], num_processes);
    }

    return 0;
}