//Falcon-180B DATASET v1.0 Category: CPU usage monitor ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

#define MAX_PROCESSES 100
#define MAX_PROCESS_NAME_LENGTH 20

typedef struct {
    int pid;
    char name[MAX_PROCESS_NAME_LENGTH];
    float cpu_usage;
} Process;

Process processes[MAX_PROCESSES];
int num_processes = 0;

void add_process(int pid, char* name) {
    if (num_processes >= MAX_PROCESSES) {
        printf("Error: Too many processes!\n");
        return;
    }

    Process* process = &processes[num_processes];
    process->pid = pid;
    strncpy(process->name, name, MAX_PROCESS_NAME_LENGTH);
    process->cpu_usage = 0.0;

    num_processes++;
}

void update_processes() {
    FILE* fp;
    char filename[50];
    sprintf(filename, "/proc/%d/stat", getpid());

    fp = fopen(filename, "r");
    if (!fp) {
        printf("Error: Cannot open file.\n");
        return;
    }

    char line[100];
    fgets(line, sizeof(line), fp);
    fclose(fp);

    char* token = strtok(line, " ");
    int pid = atoi(token);

    for (int i = 0; i < num_processes; i++) {
        if (processes[i].pid == pid) {
            processes[i].cpu_usage = 0.0;
            break;
        }
    }
}

void print_processes() {
    printf("PID\tName\tCPU Usage\n");

    for (int i = 0; i < num_processes; i++) {
        Process* process = &processes[i];
        printf("%d\t%s\t%.2f\n", process->pid, process->name, process->cpu_usage);
    }
}

int main() {
    add_process(getpid(), "Main Process");

    while (1) {
        update_processes();
        print_processes();
        sleep(1);
    }

    return 0;
}