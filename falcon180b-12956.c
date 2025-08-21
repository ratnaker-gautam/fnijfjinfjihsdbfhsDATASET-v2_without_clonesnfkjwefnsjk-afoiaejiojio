//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <errno.h>
#include <dirent.h>

#define MAX_COMMAND_LENGTH 1024
#define MAX_PROCESSES 1000
#define MAX_PROCESS_NAME_LENGTH 50

typedef struct process {
    pid_t pid;
    char name[MAX_PROCESS_NAME_LENGTH];
    int status;
} Process;

void print_processes(Process processes[], int num_processes) {
    printf("PID\tName\tStatus\n");
    for (int i = 0; i < num_processes; i++) {
        printf("%d\t%s\t%d\n", processes[i].pid, processes[i].name, processes[i].status);
    }
}

int main() {
    char command[MAX_COMMAND_LENGTH];
    pid_t pid;
    int status;
    int num_processes = 0;
    Process processes[MAX_PROCESSES];

    while (1) {
        printf("Enter command: ");
        fgets(command, MAX_COMMAND_LENGTH, stdin);
        if (strcmp(command, "exit") == 0) {
            break;
        }

        pid = fork();
        if (pid == 0) {
            // Child process
            if (execlp(command, command, NULL) == -1) {
                perror("execlp");
                exit(1);
            }
        } else if (pid > 0) {
            // Parent process
            processes[num_processes].pid = pid;
            strncpy(processes[num_processes].name, command, MAX_PROCESS_NAME_LENGTH - 1);
            processes[num_processes].name[MAX_PROCESS_NAME_LENGTH - 1] = '\0';
            num_processes++;
        } else {
            // Error forking process
            perror("fork");
        }
    }

    for (int i = 0; i < num_processes; i++) {
        waitpid(processes[i].pid, &status, WNOHANG);
        processes[i].status = status;
    }

    print_processes(processes, num_processes);

    return 0;
}