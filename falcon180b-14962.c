//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <sys/wait.h>
#include <signal.h>

#define MAX_PROCESSES 100
#define MAX_COMMAND_LENGTH 1024
#define MAX_PROCESS_NAME_LENGTH 256
#define MAX_PROCESS_ID_LENGTH 11

typedef struct process_info {
    pid_t pid;
    char command[MAX_COMMAND_LENGTH];
    char process_name[MAX_PROCESS_NAME_LENGTH];
    int process_id;
} process_info_t;

void signal_handler(int signal) {
    if (signal == SIGCHLD) {
        wait(NULL);
    }
}

int main() {
    int i;
    int num_processes = 0;
    process_info_t processes[MAX_PROCESSES];

    signal(SIGCHLD, signal_handler);

    printf("Cyberpunk System Process Viewer\n");
    while (1) {
        printf("\n");
        for (i = 0; i < num_processes; i++) {
            printf("%-10d %-30s %-20s %s\n", processes[i].pid, processes[i].command, processes[i].process_name, processes[i].process_id);
        }
        printf("\nPress 'q' to quit\n");
        fflush(stdout);

        char input[MAX_COMMAND_LENGTH];
        fgets(input, MAX_COMMAND_LENGTH, stdin);

        if (strcmp(input, "q") == 0) {
            break;
        }

        if (num_processes >= MAX_PROCESSES) {
            printf("Maximum number of processes reached\n");
            continue;
        }

        processes[num_processes].pid = fork();

        if (processes[num_processes].pid == -1) {
            printf("Fork failed\n");
            continue;
        } else if (processes[num_processes].pid == 0) {
            execlp("/bin/ls", "ls", "-l", NULL);
            exit(1);
        } else {
            num_processes++;
        }
    }

    return 0;
}