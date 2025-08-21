//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/stat.h>
#include <fcntl.h>

#define BUFFER_SIZE 1024
#define MAX_COMMAND_LENGTH 1024
#define MAX_PROCESSES 100

typedef struct {
    pid_t pid;
    char command[MAX_COMMAND_LENGTH];
} process_t;

void print_processes(process_t* processes, int num_processes) {
    printf("PID\tCommand\n");
    for (int i = 0; i < num_processes; i++) {
        printf("%d\t%s\n", processes[i].pid, processes[i].command);
    }
}

int main() {
    char input_buffer[BUFFER_SIZE];
    process_t processes[MAX_PROCESSES];
    int num_processes = 0;

    while (1) {
        printf("> ");
        fgets(input_buffer, BUFFER_SIZE, stdin);

        char* token = strtok(input_buffer, " ");
        if (token == NULL) {
            continue;
        }

        if (strcmp(token, "list") == 0) {
            print_processes(processes, num_processes);
        } else if (strcmp(token, "kill") == 0) {
            if (num_processes == 0) {
                printf("No processes to kill.\n");
            } else {
                int pid_to_kill;
                sscanf(input_buffer, "kill %d", &pid_to_kill);

                for (int i = 0; i < num_processes; i++) {
                    if (processes[i].pid == pid_to_kill) {
                        kill(pid_to_kill, SIGTERM);
                        printf("Process %d killed.\n", pid_to_kill);
                        break;
                    }
                }
            }
        } else {
            if (num_processes >= MAX_PROCESSES) {
                printf("Maximum number of processes reached.\n");
            } else {
                pid_t pid = fork();

                if (pid == -1) {
                    printf("Fork failed.\n");
                } else if (pid == 0) {
                    processes[num_processes].pid = getpid();
                    strcpy(processes[num_processes].command, input_buffer);
                    num_processes++;
                    exit(0);
                } else {
                    wait(NULL);
                }
            }
        }
    }

    return 0;
}