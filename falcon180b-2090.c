//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <sys/wait.h>

#define MAX_PROCESSES 100
#define MAX_COMMAND_LENGTH 1024
#define MAX_OUTPUT_LENGTH 4096

typedef struct {
    int pid;
    char command[MAX_COMMAND_LENGTH];
} process_t;

int num_processes = 0;
process_t processes[MAX_PROCESSES];

void add_process(int pid, char* command) {
    if (num_processes >= MAX_PROCESSES) {
        printf("Error: Too many processes.\n");
        return;
    }

    process_t* process = &processes[num_processes];
    process->pid = pid;
    strncpy(process->command, command, MAX_COMMAND_LENGTH);
    num_processes++;
}

void remove_process(int pid) {
    for (int i = 0; i < num_processes; i++) {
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
    char input_buffer[MAX_COMMAND_LENGTH];
    char output_buffer[MAX_OUTPUT_LENGTH];

    while (1) {
        printf("Enter command: ");
        fgets(input_buffer, MAX_COMMAND_LENGTH, stdin);

        char* token = strtok(input_buffer, " ");
        if (token == NULL) {
            continue;
        }

        if (strcmp(token, "list") == 0) {
            print_processes();
        } else if (strcmp(token, "kill") == 0) {
            token = strtok(NULL, " ");
            int pid = atoi(token);
            remove_process(pid);
        } else if (strcmp(token, "run") == 0) {
            token = strtok(NULL, " ");
            char* command = malloc(strlen(token) + 1);
            strcpy(command, token);

            int pid = fork();
            if (pid == 0) {
                execlp(command, command, NULL);
            } else if (pid < 0) {
                printf("Error: Failed to fork.\n");
            } else {
                add_process(pid, command);
            }

            free(command);
        }
    }

    return 0;
}