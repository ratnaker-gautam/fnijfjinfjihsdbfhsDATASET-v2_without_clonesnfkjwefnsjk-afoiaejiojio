//Falcon-180B DATASET v1.0 Category: System administration ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#define MAX_COMMAND_LENGTH 1024
#define MAX_PROCESSES 32

typedef struct {
    pid_t pid;
    char command[MAX_COMMAND_LENGTH];
} process_t;

int num_processes = 0;
process_t processes[MAX_PROCESSES];

void add_process(pid_t pid, char* command) {
    processes[num_processes].pid = pid;
    strncpy(processes[num_processes].command, command, MAX_COMMAND_LENGTH - 1);
    num_processes++;
}

int main() {
    char input[MAX_COMMAND_LENGTH];
    char* token;

    while (1) {
        printf("> ");
        fgets(input, MAX_COMMAND_LENGTH, stdin);

        token = strtok(input, " ");
        if (token == NULL) {
            continue;
        }

        if (strcmp(token, "exit") == 0) {
            break;
        } else if (strcmp(token, "ps") == 0) {
            printf("PID\tCommand\n");
            for (int i = 0; i < num_processes; i++) {
                printf("%d\t%s\n", processes[i].pid, processes[i].command);
            }
        } else if (strcmp(token, "kill") == 0) {
            token = strtok(NULL, " ");
            int pid_to_kill = atoi(token);

            for (int i = 0; i < num_processes; i++) {
                if (processes[i].pid == pid_to_kill) {
                    kill(processes[i].pid, SIGKILL);
                    printf("Process %d killed.\n", processes[i].pid);
                }
            }
        } else {
            pid_t pid = fork();

            if (pid == -1) {
                printf("Error forking process.\n");
            } else if (pid == 0) {
                execlp("sh", "sh", "-c", input, NULL);
                printf("Error executing command.\n");
                exit(1);
            } else {
                add_process(pid, input);
            }
        }
    }

    return 0;
}