//Falcon-180B DATASET v1.0 Category: System boot optimizer ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/stat.h>
#include <fcntl.h>

#define MAX_PROCESSES 10
#define MAX_COMMAND_LENGTH 1024

typedef struct process {
    pid_t pid;
    char *command;
    int status;
    int exit_code;
} process_t;

process_t processes[MAX_PROCESSES];
int num_processes = 0;

void launch_process(char *command) {
    int i;
    for (i = 0; i < num_processes; i++) {
        if (processes[i].pid == 0) {
            processes[i].pid = fork();
            if (processes[i].pid == 0) {
                execlp(command, command, NULL);
                exit(1);
            } else if (processes[i].pid == -1) {
                printf("Error forking process.\n");
                exit(1);
            }
            break;
        }
    }
    if (i == num_processes) {
        printf("Too many processes running.\n");
        exit(1);
    }
    num_processes++;
}

void wait_for_process(int pid) {
    int status;
    waitpid(pid, &status, 0);
    processes[pid].status = status;
    processes[pid].exit_code = WEXITSTATUS(status);
}

void print_processes() {
    int i;
    for (i = 0; i < num_processes; i++) {
        if (processes[i].pid!= 0) {
            printf("%d: %s (status %d)\n", processes[i].pid, processes[i].command, processes[i].status);
        }
    }
}

void cleanup_process(int pid) {
    int i;
    for (i = 0; i < num_processes; i++) {
        if (processes[i].pid == pid) {
            free(processes[i].command);
            processes[i].pid = 0;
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
        input[strcspn(input, "\n")] = '\0';
        if (strcmp(input, "exit") == 0) {
            break;
        }
        launch_process(input);
    }
    return 0;
}