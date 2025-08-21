//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <sys/wait.h>
#include <errno.h>
#include <ctype.h>

#define MAX_COMMAND_LENGTH 1024

struct process {
    char name[MAX_COMMAND_LENGTH];
    int pid;
    int status;
};

void print_processes(struct process *processes, int num_processes) {
    for (int i = 0; i < num_processes; i++) {
        printf("%s (%d)\n", processes[i].name, processes[i].pid);
    }
}

int main() {
    char input[MAX_COMMAND_LENGTH];
    char *token;
    int num_processes = 0;
    struct process processes[100];

    while (1) {
        printf("Enter command: ");
        fgets(input, MAX_COMMAND_LENGTH, stdin);

        token = strtok(input, " ");
        if (token == NULL) {
            continue;
        }

        if (strcmp(token, "list") == 0) {
            print_processes(processes, num_processes);
        } else if (strcmp(token, "kill") == 0) {
            token = strtok(NULL, " ");
            if (token == NULL) {
                printf("Usage: kill <pid>\n");
            } else {
                int pid = atoi(token);
                for (int i = 0; i < num_processes; i++) {
                    if (processes[i].pid == pid) {
                        kill(processes[i].pid, SIGTERM);
                        processes[i].status = -1;
                        break;
                    }
                }
            }
        } else {
            int pid = fork();
            if (pid == -1) {
                printf("Error forking\n");
            } else if (pid == 0) {
                char *args[MAX_COMMAND_LENGTH / 2];
                int num_args = 0;
                token = strtok(NULL, " ");
                while (token!= NULL) {
                    args[num_args++] = token;
                    token = strtok(NULL, " ");
                }
                args[num_args] = NULL;

                execvp(args[0], args);
                perror("execvp");
                exit(1);
            } else {
                processes[num_processes].pid = pid;
                strcpy(processes[num_processes].name, input);
                num_processes++;
            }
        }
    }

    return 0;
}