//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/wait.h>
#include <signal.h>

#define MAX_PROCESSES 100
#define MAX_COMMAND_LENGTH 100

struct process {
    int pid;
    char command[MAX_COMMAND_LENGTH];
};

int num_processes = 0;
struct process processes[MAX_PROCESSES];

void add_process(int pid, char* command) {
    if (num_processes >= MAX_PROCESSES) {
        printf("Error: Maximum number of processes reached.\n");
        return;
    }

    processes[num_processes].pid = pid;
    strncpy(processes[num_processes].command, command, MAX_COMMAND_LENGTH);
    num_processes++;
}

void remove_process(int pid) {
    int i;
    for (i = 0; i < num_processes; i++) {
        if (processes[i].pid == pid) {
            memmove(&processes[i], &processes[i+1], (num_processes-i-1)*sizeof(struct process));
            num_processes--;
            break;
        }
    }
}

void print_processes() {
    printf("PID\tCommand\n");
    printf("-------------------------------------------\n");
    int i;
    for (i = 0; i < num_processes; i++) {
        printf("%d\t%s\n", processes[i].pid, processes[i].command);
    }
}

int main() {
    char input[MAX_COMMAND_LENGTH];
    while (1) {
        printf("Enter a command: ");
        fgets(input, MAX_COMMAND_LENGTH, stdin);
        char* token = strtok(input, " ");
        if (token == NULL) {
            continue;
        }

        if (strcmp(token, "add") == 0) {
            int pid;
            char* command = strtok(NULL, " ");
            sscanf(command, "%d", &pid);
            add_process(pid, command);
        } else if (strcmp(token, "remove") == 0) {
            int pid;
            char* command = strtok(NULL, " ");
            sscanf(command, "%d", &pid);
            remove_process(pid);
        } else if (strcmp(token, "print") == 0) {
            print_processes();
        } else {
            system(input);
        }
    }

    return 0;
}