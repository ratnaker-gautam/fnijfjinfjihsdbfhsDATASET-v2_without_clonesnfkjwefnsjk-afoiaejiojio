//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/stat.h>
#include <fcntl.h>

#define MAX_PROCESSES 100
#define MAX_COMMAND_LEN 80

typedef struct {
    pid_t pid;
    char command[MAX_COMMAND_LEN];
} process_t;

int main() {
    int num_processes = 0;
    process_t processes[MAX_PROCESSES];

    while (1) {
        printf("Enter command to search for process (or type 'exit' to quit): ");
        char input[MAX_COMMAND_LEN];
        fgets(input, sizeof(input), stdin);

        if (strcmp(input, "exit") == 0) {
            break;
        }

        char *command = strtok(input, " ");
        if (command == NULL) {
            continue;
        }

        int i;
        for (i = 0; i < num_processes; i++) {
            if (strcmp(processes[i].command, command) == 0) {
                printf("Process already found.\n");
                break;
            }
        }

        if (i == num_processes) {
            num_processes++;
            if (num_processes >= MAX_PROCESSES) {
                printf("Maximum number of processes reached.\n");
                continue;
            }

            processes[i].pid = fork();

            if (processes[i].pid == -1) {
                perror("fork");
                exit(1);
            } else if (processes[i].pid == 0) {
                execlp(command, command, NULL);
                perror("execlp");
                exit(1);
            } else {
                waitpid(processes[i].pid, NULL, 0);
            }
        }
    }

    return 0;
}