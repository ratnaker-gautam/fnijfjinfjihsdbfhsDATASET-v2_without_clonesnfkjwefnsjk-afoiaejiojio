//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <dirent.h>
#include <sys/wait.h>

#define MAX_PROCESSES 1000
#define MAX_COMMAND_LENGTH 1000

typedef struct {
    char command[MAX_COMMAND_LENGTH];
    int pid;
    int status;
} process_t;

void print_processes(process_t *processes, int num_processes) {
    for (int i = 0; i < num_processes; i++) {
        printf("PID: %d\tCommand: %s\n", processes[i].pid, processes[i].command);
    }
}

int main() {
    char input[MAX_COMMAND_LENGTH];
    char *command = NULL;
    process_t processes[MAX_PROCESSES];
    int num_processes = 0;

    while (1) {
        printf("Enter a command to view its process or type 'exit' to quit: ");
        fgets(input, MAX_COMMAND_LENGTH, stdin);

        if (strcmp(input, "exit") == 0) {
            break;
        }

        command = strtok(input, " ");
        if (command == NULL) {
            continue;
        }

        processes[num_processes].pid = fork();
        if (processes[num_processes].pid == 0) {
            execlp(command, command, NULL);
            exit(1);
        } else if (processes[num_processes].pid == -1) {
            printf("Error forking process.\n");
            continue;
        }

        processes[num_processes].status = 0;
        num_processes++;
    }

    int status;
    while (wait(&status) > 0) {
        for (int i = 0; i < num_processes; i++) {
            if (processes[i].pid == waitpid(processes[i].pid, &status, WNOHANG)) {
                processes[i].status = status;
            }
        }
    }

    print_processes(processes, num_processes);

    return 0;
}