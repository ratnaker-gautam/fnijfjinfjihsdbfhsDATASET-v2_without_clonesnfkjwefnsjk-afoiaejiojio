//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <signal.h>

#define MAX_PROCESSES 100
#define PROCESS_NAME_LENGTH 16

struct process {
    int pid;
    char name[PROCESS_NAME_LENGTH];
    int status;
};

void sigchld_handler(int signum) {
    while (waitpid(-1, NULL, WNOHANG) > 0) {
        // do nothing
    }
}

int main() {
    signal(SIGCHLD, sigchld_handler);

    int num_processes = 0;
    struct process processes[MAX_PROCESSES];

    while (num_processes < MAX_PROCESSES) {
        printf("Enter process ID (or type 'q' to quit): ");
        char input[PROCESS_NAME_LENGTH];
        fgets(input, PROCESS_NAME_LENGTH, stdin);

        if (strcmp(input, "q") == 0) {
            break;
        }

        int pid = atoi(input);

        if (pid <= 0) {
            printf("Invalid process ID\n");
            continue;
        }

        struct process *process = &processes[num_processes];
        process->pid = pid;
        process->status = 0;
        strncpy(process->name, input, PROCESS_NAME_LENGTH - 1);
        process->name[PROCESS_NAME_LENGTH - 1] = '\0';

        num_processes++;
    }

    int max_processes_displayed = 0;

    while (1) {
        printf("\n");
        printf("+----+---------------------+------------------+\n");
        printf("| PID | Process Name        | Status           |\n");
        printf("+----+---------------------+------------------+\n");

        for (int i = 0; i < num_processes; i++) {
            struct process *process = &processes[i];

            if (process->status == 0) {
                int status;
                waitpid(process->pid, &status, WNOHANG);
                process->status = status;
            }

            if (process->status == 0) {
                continue;
            }

            if (max_processes_displayed < MAX_PROCESSES) {
                printf("| %4d | %-16s | %s |\n", process->pid, process->name, "");
                max_processes_displayed++;
            }
        }

        printf("+----+---------------------+------------------+\n");
        printf("\n");

        sleep(1);
    }

    return 0;
}