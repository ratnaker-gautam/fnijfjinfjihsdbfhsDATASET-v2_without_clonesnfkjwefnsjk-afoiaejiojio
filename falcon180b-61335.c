//Falcon-180B DATASET v1.0 Category: System administration ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/stat.h>
#include <fcntl.h>

#define MAX_COMMAND_LENGTH 1024
#define MAX_PROCESSES 100

typedef struct process {
    int pid;
    char command[MAX_COMMAND_LENGTH];
} Process;

Process processes[MAX_PROCESSES];
int num_processes = 0;

void launch_process(char* command) {
    int pid = fork();

    if (pid == -1) {
        printf("Error forking process.\n");
        return;
    } else if (pid > 0) {
        processes[num_processes].pid = pid;
        strncpy(processes[num_processes].command, command, MAX_COMMAND_LENGTH);
        num_processes++;
        wait(NULL);
    } else {
        execlp(command, command, NULL);
    }
}

void list_processes() {
    printf("PID\tCommand\n");
    for (int i = 0; i < num_processes; i++) {
        printf("%d\t%s\n", processes[i].pid, processes[i].command);
    }
}

void kill_process(int pid) {
    for (int i = 0; i < num_processes; i++) {
        if (processes[i].pid == pid) {
            kill(pid, SIGKILL);
            wait(NULL);
            num_processes--;
            break;
        }
    }
}

int main() {
    char input[MAX_COMMAND_LENGTH];

    while (1) {
        printf("> ");
        fgets(input, MAX_COMMAND_LENGTH, stdin);

        char* token = strtok(input, " ");
        if (token == NULL) {
            continue;
        }

        if (strcmp(token, "launch") == 0) {
            char* command = strtok(NULL, " ");
            if (command == NULL) {
                printf("Error: missing command.\n");
            } else {
                launch_process(command);
            }
        } else if (strcmp(token, "list") == 0) {
            list_processes();
        } else if (strcmp(token, "kill") == 0) {
            int pid;
            sscanf(input, "kill %d", &pid);
            kill_process(pid);
        } else {
            printf("Error: invalid command.\n");
        }
    }

    return 0;
}