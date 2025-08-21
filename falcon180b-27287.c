//Falcon-180B DATASET v1.0 Category: System administration ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <errno.h>

#define MAX_PROCESSES 10
#define MAX_COMMAND_LENGTH 1024

typedef struct process {
    pid_t pid;
    char command[MAX_COMMAND_LENGTH];
} Process;

Process processes[MAX_PROCESSES];
int num_processes = 0;

void add_process(pid_t pid, char* command) {
    if (num_processes >= MAX_PROCESSES) {
        printf("Error: Too many processes\n");
        return;
    }

    processes[num_processes].pid = pid;
    strncpy(processes[num_processes].command, command, MAX_COMMAND_LENGTH);
    num_processes++;
}

void remove_process(pid_t pid) {
    int i;
    for (i = 0; i < num_processes; i++) {
        if (processes[i].pid == pid) {
            processes[i] = processes[num_processes - 1];
            num_processes--;
            break;
        }
    }
}

void print_processes() {
    int i;
    for (i = 0; i < num_processes; i++) {
        printf("%d: %s\n", processes[i].pid, processes[i].command);
    }
}

int main() {
    char input[MAX_COMMAND_LENGTH];
    while (1) {
        printf("Enter command: ");
        fgets(input, MAX_COMMAND_LENGTH, stdin);

        char* token = strtok(input, " ");
        if (token == NULL) {
            continue;
        }

        if (strcmp(token, "add") == 0) {
            token = strtok(NULL, " ");
            pid_t pid = atoi(token);
            token = strtok(NULL, " ");
            add_process(pid, token);
        } else if (strcmp(token, "remove") == 0) {
            token = strtok(NULL, " ");
            pid_t pid = atoi(token);
            remove_process(pid);
        } else if (strcmp(token, "list") == 0) {
            print_processes();
        }
    }

    return 0;
}