//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/wait.h>
#include <errno.h>

#define MAX_PROCESSES 100
#define MAX_COMMAND_LENGTH 256

typedef struct {
    int pid;
    char command[MAX_COMMAND_LENGTH];
} Process;

int num_processes = 0;
Process processes[MAX_PROCESSES];

void add_process(int pid, char* command) {
    if (num_processes >= MAX_PROCESSES) {
        printf("Error: Too many processes\n");
        return;
    }

    Process* process = &processes[num_processes];
    process->pid = pid;
    strncpy(process->command, command, MAX_COMMAND_LENGTH);
    num_processes++;
}

void remove_process(int pid) {
    for (int i = 0; i < num_processes; i++) {
        if (processes[i].pid == pid) {
            memmove(&processes[i], &processes[i+1], sizeof(Process) * (num_processes - i - 1));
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
    char input[MAX_COMMAND_LENGTH];
    while (1) {
        printf("> ");
        fgets(input, MAX_COMMAND_LENGTH, stdin);

        char* command = strtok(input, " ");
        if (command == NULL) {
            continue;
        }

        if (strcmp(command, "list") == 0) {
            print_processes();
        } else if (strcmp(command, "add") == 0) {
            char* pid_str = strtok(NULL, " ");
            int pid = atoi(pid_str);

            char* command_str = strtok(NULL, " ");
            strncpy(input, command_str, MAX_COMMAND_LENGTH);

            add_process(pid, input);
        } else if (strcmp(command, "remove") == 0) {
            char* pid_str = strtok(NULL, " ");
            int pid = atoi(pid_str);

            remove_process(pid);
        } else {
            printf("Invalid command\n");
        }
    }

    return 0;
}