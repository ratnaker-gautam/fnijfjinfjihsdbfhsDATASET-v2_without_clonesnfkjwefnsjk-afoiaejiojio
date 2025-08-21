//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <errno.h>
#include <sys/wait.h>
#include <signal.h>
#include <limits.h>

#define MAX_PROCESSES 1024
#define MAX_COMMAND_LENGTH 1024

typedef struct process {
    pid_t pid;
    char command[MAX_COMMAND_LENGTH];
} process_t;

process_t processes[MAX_PROCESSES];
int num_processes = 0;

void add_process(pid_t pid, char* command) {
    if (num_processes >= MAX_PROCESSES) {
        printf("Error: Too many processes\n");
        return;
    }

    process_t* process = &processes[num_processes];
    process->pid = pid;
    strncpy(process->command, command, MAX_COMMAND_LENGTH);
    num_processes++;
}

void remove_process(pid_t pid) {
    int i;
    for (i = 0; i < num_processes; i++) {
        if (processes[i].pid == pid) {
            memmove(&processes[i], &processes[i+1], sizeof(process_t) * (num_processes - i - 1));
            num_processes--;
            break;
        }
    }
}

void print_processes() {
    printf("PID\tCommand\n");
    for (int i = 0; i < num_processes; i++) {
        printf("%d\t%s\n", processes[i].pid, processes[i].command);
    }
}

int main() {
    char input[1024];
    while (1) {
        printf("> ");
        fgets(input, sizeof(input), stdin);

        char* token = strtok(input, " ");
        if (token == NULL) {
            continue;
        }

        if (strcmp(token, "list") == 0) {
            print_processes();
        } else if (strcmp(token, "add") == 0) {
            token = strtok(NULL, " ");
            if (token == NULL) {
                printf("Error: Missing command\n");
                continue;
            }

            add_process(atoi(token), input + strlen(token) + 1);
        } else if (strcmp(token, "remove") == 0) {
            token = strtok(NULL, " ");
            if (token == NULL) {
                printf("Error: Missing PID\n");
                continue;
            }

            remove_process(atoi(token));
        } else {
            printf("Error: Unknown command\n");
        }
    }

    return 0;
}