//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: multiplayer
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
#define MAX_COMMAND_LENGTH 256
#define MAX_PROCESS_NAME_LENGTH 16

typedef struct {
    pid_t pid;
    char name[MAX_PROCESS_NAME_LENGTH];
    int status;
} Process;

void print_processes(Process *processes, int num_processes) {
    printf("PID\tName\tStatus\n");
    for (int i = 0; i < num_processes; i++) {
        printf("%d\t%s\t%d\n", processes[i].pid, processes[i].name, processes[i].status);
    }
}

int main() {
    char command[MAX_COMMAND_LENGTH];
    pid_t pid;
    int status;
    Process processes[MAX_PROCESSES];
    int num_processes = 0;

    signal(SIGCHLD, SIG_IGN);

    while (1) {
        printf("Enter command: ");
        fgets(command, MAX_COMMAND_LENGTH, stdin);

        if (strcmp(command, "exit") == 0) {
            break;
        }

        pid = fork();

        if (pid == -1) {
            printf("Error forking process\n");
            continue;
        } else if (pid == 0) {
            execlp(command, command, NULL);
            exit(1);
        } else {
            processes[num_processes].pid = pid;
            processes[num_processes].name[0] = '\0';
            num_processes++;
        }
    }

    while (waitpid(0, &status, WNOHANG) > 0) {
        for (int i = 0; i < num_processes; i++) {
            if (processes[i].pid == status) {
                strncpy(processes[i].name, command, MAX_PROCESS_NAME_LENGTH);
                processes[i].status = status;
                break;
            }
        }
    }

    print_processes(processes, num_processes);

    return 0;
}