//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_PROCESSES 100
#define MAX_COMMAND_LENGTH 80

// struct to hold process information
typedef struct {
    int pid;
    char command[MAX_COMMAND_LENGTH];
} process_t;

// function prototypes
void get_processes(process_t processes[], int count);
int compare_processes(const void *a, const void *b);

// main function
int main() {
    process_t processes[MAX_PROCESSES];
    int count = 0;

    get_processes(processes, &count);

    qsort(processes, count, sizeof(process_t), compare_processes);

    for (int i = 0; i < count; i++) {
        printf("%d: %s\n", processes[i].pid, processes[i].command);
    }

    return 0;
}

// function to get list of running processes
void get_processes(process_t processes[], int count) {
    FILE *fp;
    char line[MAX_COMMAND_LENGTH];
    char *token;

    fp = fopen("/proc/self/status", "r");
    if (fp == NULL) {
        printf("Error: could not open /proc/self/status\n");
        exit(1);
    }

    count = 0;
    while (fgets(line, sizeof(line), fp)!= NULL) {
        token = strtok(line, " ");
        if (token!= NULL && strcmp(token, "Name:") == 0) {
            token = strtok(NULL, " ");
            strncpy(processes[count].command, token, MAX_COMMAND_LENGTH - 1);
            processes[count].command[MAX_COMMAND_LENGTH - 1] = '\0';
            processes[count].pid = getpid();
            count++;
        }
    }

    fclose(fp);
}

// function to compare processes by PID
int compare_processes(const void *a, const void *b) {
    const process_t *process_a = (const process_t *)a;
    const process_t *process_b = (const process_t *)b;

    return process_a->pid - process_b->pid;
}