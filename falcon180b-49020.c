//Falcon-180B DATASET v1.0 Category: System administration ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#define MAX_COMMAND_LENGTH 1024
#define MAX_PROCESSES 10

typedef struct {
    char command[MAX_COMMAND_LENGTH];
    int pid;
    int status;
} process_t;

int num_processes = 0;
process_t processes[MAX_PROCESSES];

void start_process(char *command) {
    if (num_processes >= MAX_PROCESSES) {
        printf("Error: Maximum number of processes reached.\n");
        return;
    }

    int pid = fork();
    if (pid == -1) {
        printf("Error: Failed to fork process.\n");
        return;
    } else if (pid == 0) {
        if (execvp(command, NULL) == -1) {
            printf("Error: Failed to execute command.\n");
            exit(1);
        }
    } else {
        processes[num_processes].command[0] = '\0';
        strncpy(processes[num_processes].command, command, MAX_COMMAND_LENGTH - 1);
        processes[num_processes].pid = pid;
        num_processes++;
    }
}

void kill_process(int pid) {
    for (int i = 0; i < num_processes; i++) {
        if (processes[i].pid == pid) {
            kill(processes[i].pid, SIGKILL);
            processes[i].status = -1;
            break;
        }
    }
}

void list_processes() {
    printf("PID\tCommand\tStatus\n");
    for (int i = 0; i < num_processes; i++) {
        if (processes[i].command[0]!= '\0') {
            printf("%d\t%s\t%d\n", processes[i].pid, processes[i].command, processes[i].status);
        }
    }
}

int main() {
    char input[MAX_COMMAND_LENGTH];
    while (1) {
        printf("Enter command (or type 'list' to list processes): ");
        fgets(input, MAX_COMMAND_LENGTH, stdin);

        if (strcmp(input, "list") == 0) {
            list_processes();
        } else {
            start_process(input);
        }
    }

    return 0;
}