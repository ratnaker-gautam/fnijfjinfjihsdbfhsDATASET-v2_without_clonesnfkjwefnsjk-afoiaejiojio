//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include <fcntl.h>
#include <signal.h>

#define MAX_COMMAND_LENGTH 1024
#define MAX_PROCESSES 100
#define DELAY_TIME 3

typedef struct process_info {
    pid_t pid;
    char command[MAX_COMMAND_LENGTH];
    int status;
} ProcessInfo;

ProcessInfo processes[MAX_PROCESSES];
int num_processes = 0;

void handle_sigchld(int signum) {
    while (waitpid(-1, NULL, WNOHANG) > 0) {
        for (int i = 0; i < num_processes; ++i) {
            if (processes[i].pid == -1) {
                processes[i].pid = 0;
                processes[i].status = 0;
                break;
            }
        }
        --num_processes;
    }
}

void add_process(pid_t pid, char* command) {
    if (num_processes >= MAX_PROCESSES) {
        printf("Maximum number of processes reached\n");
        return;
    }

    for (int i = 0; i < num_processes; ++i) {
        if (processes[i].pid == 0) {
            strncpy(processes[i].command, command, MAX_COMMAND_LENGTH);
            processes[i].pid = pid;
            processes[i].status = 0;
            ++num_processes;
            break;
        }
    }
}

void remove_process(pid_t pid) {
    for (int i = 0; i < num_processes; ++i) {
        if (processes[i].pid == pid) {
            processes[i].pid = 0;
            processes[i].status = 0;
            --num_processes;
            break;
        }
    }
}

void update_process_status() {
    for (int i = 0; i < num_processes; ++i) {
        if (processes[i].pid!= 0) {
            int status;
            waitpid(processes[i].pid, &status, WNOHANG);
            processes[i].status = status;
        }
    }
}

void print_process_info() {
    printf("PID\tCommand\tStatus\n");
    for (int i = 0; i < num_processes; ++i) {
        if (processes[i].pid!= 0) {
            printf("%d\t%s\t%d\n", processes[i].pid, processes[i].command, processes[i].status);
        }
    }
}

int main() {
    signal(SIGCHLD, handle_sigchld);

    char input[MAX_COMMAND_LENGTH];
    while (1) {
        printf("Enter command to execute (or type 'exit' to quit):\n");
        fgets(input, MAX_COMMAND_LENGTH, stdin);

        if (strcmp(input, "exit") == 0) {
            break;
        }

        pid_t pid = fork();
        if (pid == -1) {
            printf("Fork failed\n");
            continue;
        } else if (pid == 0) {
            execlp(input, input, NULL);
            exit(1);
        } else {
            add_process(pid, input);
        }
    }

    return 0;
}