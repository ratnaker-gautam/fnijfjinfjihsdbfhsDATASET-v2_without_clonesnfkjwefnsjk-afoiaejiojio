//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/wait.h>
#include <errno.h>

#define MAX_PROCESSES 100
#define MAX_COMMAND_LENGTH 1024

typedef struct process {
    int pid;
    char command[MAX_COMMAND_LENGTH];
    int status;
} process_t;

void print_processes(process_t processes[], int num_processes) {
    printf("PID\tCommand\tStatus\n");
    for(int i=0; i<num_processes; i++) {
        printf("%d\t%s\t%d\n", processes[i].pid, processes[i].command, processes[i].status);
    }
}

int main() {
    process_t processes[MAX_PROCESSES];
    int num_processes = 0;

    while(1) {
        int max_processes = MAX_PROCESSES;
        if(num_processes > 0) {
            max_processes = num_processes;
        }

        int num_running_processes = 0;
        for(int i=0; i<max_processes; i++) {
            if(processes[i].pid > 0) {
                num_running_processes++;
            }
        }

        if(num_running_processes == 0) {
            printf("No running processes\n");
        } else {
            int status;
            pid_t pid;

            for(int i=0; i<max_processes; i++) {
                if(processes[i].pid > 0) {
                    pid = waitpid(processes[i].pid, &status, WNOHANG);

                    if(pid == -1) {
                        if(errno == ECHILD) {
                            processes[i].status = -1;
                        } else {
                            perror("waitpid");
                            exit(1);
                        }
                    } else if(pid > 0) {
                        processes[i].status = status;
                    }
                }
            }

            print_processes(processes, num_processes);
        }

        printf("Enter command to execute: ");
        char command[MAX_COMMAND_LENGTH];
        fgets(command, MAX_COMMAND_LENGTH, stdin);
        command[strcspn(command, "\n")] = '\0';

        pid_t pid = fork();

        if(pid == -1) {
            perror("fork");
            exit(1);
        } else if(pid == 0) {
            execlp(command, command, NULL);
            perror("execlp");
            exit(1);
        } else {
            processes[num_processes].pid = pid;
            strcpy(processes[num_processes].command, command);
            processes[num_processes].status = 0;
            num_processes++;
        }
    }

    return 0;
}