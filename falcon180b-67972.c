//Falcon-180B DATASET v1.0 Category: Task Scheduler ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

#define MAX_PROCS 10
#define MAX_COMMANDS 100

typedef struct {
    pid_t pid;
    char *command;
    int status;
} process_t;

int num_procs = 0;
process_t procs[MAX_PROCS];

void add_process(char *command) {
    if (num_procs >= MAX_PROCS) {
        printf("Error: Maximum number of processes reached.\n");
        return;
    }

    process_t *proc = &procs[num_procs];
    proc->pid = fork();

    if (proc->pid == -1) {
        printf("Error: Failed to fork process.\n");
        return;
    } else if (proc->pid == 0) {
        execvp(command, command);
        printf("Error: Failed to execute command.\n");
        exit(1);
    }

    num_procs++;
}

void remove_process(int pid) {
    for (int i = 0; i < num_procs; i++) {
        if (procs[i].pid == pid) {
            waitpid(pid, &procs[i].status, WNOHANG);
            num_procs--;
            break;
        }
    }
}

void list_processes() {
    printf("Processes:\n");
    for (int i = 0; i < num_procs; i++) {
        printf("%d: %s\n", procs[i].pid, procs[i].command);
    }
}

int main() {
    char input[MAX_COMMANDS];

    while (1) {
        printf("> ");
        fgets(input, MAX_COMMANDS, stdin);

        char *command = strtok(input, " ");
        if (command == NULL) {
            continue;
        }

        if (strcmp(command, "add") == 0) {
            char *process_command = strtok(NULL, " ");
            if (process_command == NULL) {
                printf("Error: Process command required.\n");
            } else {
                add_process(process_command);
            }
        } else if (strcmp(command, "remove") == 0) {
            int pid = atoi(strtok(NULL, " "));
            if (pid <= 0) {
                printf("Error: Invalid PID.\n");
            } else {
                remove_process(pid);
            }
        } else if (strcmp(command, "list") == 0) {
            list_processes();
        } else {
            printf("Error: Invalid command.\n");
        }
    }

    return 0;
}