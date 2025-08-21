//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/wait.h>

#define MAX_LINE 1024
#define MAX_PROCESSES 100

typedef struct {
    int pid;
    char name[MAX_LINE];
    int status;
} process_t;

int num_processes = 0;
process_t processes[MAX_PROCESSES];

void add_process(int pid, char* name) {
    if (num_processes >= MAX_PROCESSES) {
        printf("Error: Maximum number of processes reached.\n");
        return;
    }

    processes[num_processes].pid = pid;
    strcpy(processes[num_processes].name, name);
    processes[num_processes].status = 0;
    num_processes++;
}

void remove_process(int pid) {
    int i;
    for (i = 0; i < num_processes; i++) {
        if (processes[i].pid == pid) {
            processes[i].status = 1;
            break;
        }
    }
}

void print_processes() {
    int i;
    printf("PID\tName\tStatus\n");
    for (i = 0; i < num_processes; i++) {
        if (processes[i].status == 0) {
            printf("%d\t%s\tRunning\n", processes[i].pid, processes[i].name);
        } else {
            printf("%d\t%s\tTerminated\n", processes[i].pid, processes[i].name);
        }
    }
}

int main() {
    char input[MAX_LINE];

    while (1) {
        printf("Enter command: ");
        fgets(input, MAX_LINE, stdin);

        if (strcmp(input, "list") == 0) {
            print_processes();
        } else if (strcmp(input, "add") == 0) {
            char* token = strtok(input, " ");
            int pid = atoi(token);
            char* name = strtok(NULL, " ");
            add_process(pid, name);
        } else if (strcmp(input, "remove") == 0) {
            char* token = strtok(input, " ");
            int pid = atoi(token);
            remove_process(pid);
        } else if (strcmp(input, "exit") == 0) {
            break;
        } else {
            printf("Invalid command.\n");
        }
    }

    return 0;
}