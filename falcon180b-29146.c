//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/stat.h>
#include <fcntl.h>

#define MAX_PROCESSES 100
#define MAX_COMMAND_LENGTH 1024

typedef struct {
    int pid;
    char command[MAX_COMMAND_LENGTH];
} Process;

void print_processes(Process processes[], int num_processes) {
    printf("PID\tCommand\n");
    for (int i = 0; i < num_processes; i++) {
        printf("%d\t%s\n", processes[i].pid, processes[i].command);
    }
}

int main() {
    Process processes[MAX_PROCESSES];
    int num_processes = 0;

    char input_buffer[MAX_COMMAND_LENGTH];

    while (1) {
        printf("Enter a command: ");
        fgets(input_buffer, MAX_COMMAND_LENGTH, stdin);

        if (strlen(input_buffer) == 0) {
            continue;
        }

        char *command = strtok(input_buffer, " ");
        if (command == NULL) {
            continue;
        }

        if (strcmp(command, "list") == 0) {
            print_processes(processes, num_processes);
        } else if (strcmp(command, "kill") == 0) {
            int pid_to_kill;
            char *pid_str = strtok(NULL, " ");
            if (pid_str == NULL) {
                printf("No PID specified.\n");
            } else {
                pid_to_kill = atoi(pid_str);
                for (int i = 0; i < num_processes; i++) {
                    if (processes[i].pid == pid_to_kill) {
                        kill(pid_to_kill, SIGKILL);
                        printf("Process %d killed.\n", pid_to_kill);
                        break;
                    }
                }
            }
        } else if (strcmp(command, "run") == 0) {
            char *command_to_run = strtok(NULL, " ");
            if (command_to_run == NULL) {
                printf("No command specified.\n");
            } else {
                pid_t pid = fork();
                if (pid == 0) {
                    execlp(command_to_run, command_to_run, NULL);
                    exit(1);
                } else if (pid < 0) {
                    printf("Error forking process.\n");
                } else {
                    processes[num_processes].pid = pid;
                    strcpy(processes[num_processes].command, command_to_run);
                    num_processes++;
                }
            }
        } else {
            printf("Invalid command.\n");
        }
    }

    return 0;
}