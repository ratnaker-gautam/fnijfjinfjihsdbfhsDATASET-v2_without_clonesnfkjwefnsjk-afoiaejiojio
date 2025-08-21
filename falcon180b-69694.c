//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#define MAX_PROCESSES 100
#define MAX_PROCESS_NAME_LENGTH 100

typedef struct process {
    int pid;
    int status;
    char name[MAX_PROCESS_NAME_LENGTH];
    int is_running;
} Process;

void print_processes(Process *processes, int num_processes) {
    for (int i = 0; i < num_processes; i++) {
        printf("%d %s %s\n", processes[i].pid, processes[i].name, processes[i].is_running? "Running" : "Not Running");
    }
}

int main() {
    Process processes[MAX_PROCESSES];
    int num_processes = 0;
    int max_processes = MAX_PROCESSES;

    while (1) {
        char input[100];
        printf("Enter a command: ");
        fgets(input, 100, stdin);

        if (strcmp(input, "exit") == 0) {
            break;
        }

        pid_t pid = fork();

        if (pid == 0) {
            execlp(input, input, NULL);
            exit(1);
        } else if (pid == -1) {
            printf("Error forking process\n");
        } else {
            int status;
            waitpid(pid, &status, 0);

            for (int i = 0; i < num_processes; i++) {
                if (processes[i].pid == pid) {
                    processes[i].status = status;
                    processes[i].is_running = 0;
                    break;
                }
            }

            if (num_processes < max_processes) {
                strncpy(processes[num_processes].name, input, MAX_PROCESS_NAME_LENGTH);
                processes[num_processes].pid = pid;
                processes[num_processes].status = status;
                processes[num_processes].is_running = 0;
                num_processes++;
            }
        }
    }

    print_processes(processes, num_processes);

    return 0;
}