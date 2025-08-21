//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <errno.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <signal.h>

#define MAX_COMMAND_LENGTH 1024
#define MAX_PROCESSES 100

typedef struct process {
    int pid;
    char command[MAX_COMMAND_LENGTH];
    int status;
    int exit_code;
} Process;

void print_processes(Process *processes, int num_processes) {
    for (int i = 0; i < num_processes; i++) {
        printf("%d: %s (%d)\n", processes[i].pid, processes[i].command, processes[i].status);
    }
}

void add_process(Process *processes, int num_processes, int pid, char *command) {
    for (int i = 0; i < num_processes; i++) {
        if (processes[i].pid == 0) {
            processes[i].pid = pid;
            strncpy(processes[i].command, command, MAX_COMMAND_LENGTH);
            break;
        }
    }
    num_processes++;
}

void remove_process(Process *processes, int *num_processes, int pid) {
    for (int i = 0; i < *num_processes; i++) {
        if (processes[i].pid == pid) {
            processes[i].pid = 0;
            processes[i].status = 0;
            break;
        }
    }
    *num_processes--;
}

void update_process_status(Process *processes, int num_processes) {
    for (int i = 0; i < num_processes; i++) {
        if (processes[i].pid > 0) {
            int status;
            waitpid(processes[i].pid, &status, WNOHANG);
            processes[i].status = status;
        }
    }
}

int main() {
    int num_processes = 0;
    Process processes[MAX_PROCESSES];

    while (1) {
        system("clear");
        printf("Enter command to run or type 'q' to quit:\n");
        char command[MAX_COMMAND_LENGTH];
        fgets(command, MAX_COMMAND_LENGTH, stdin);

        if (strcmp(command, "q") == 0) {
            break;
        }

        pid_t pid = fork();

        if (pid == -1) {
            perror("fork");
            continue;
        } else if (pid == 0) {
            execlp(command, command, NULL);
            perror("execlp");
            exit(1);
        } else {
            add_process(processes, num_processes, pid, command);
        }
    }

    return 0;
}