//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: portable
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<unistd.h>
#include<sys/wait.h>
#include<sys/stat.h>
#include<fcntl.h>
#include<errno.h>
#include<sys/types.h>
#include<signal.h>
#include<ctype.h>

#define MAX_PROCESSES 100
#define MAX_COMMAND_LENGTH 100

typedef struct process {
    int pid;
    char command[MAX_COMMAND_LENGTH];
} Process;

Process processes[MAX_PROCESSES];
int num_processes = 0;

void sigchld_handler(int signum) {
    while(waitpid(-1, NULL, WNOHANG) > 0) {
        for(int i=0; i<num_processes; i++) {
            if(processes[i].pid == -1) {
                processes[i].pid = 0;
                break;
            }
        }
        num_processes--;
    }
}

void print_processes() {
    printf("PID\tCOMMAND\n");
    for(int i=0; i<num_processes; i++) {
        printf("%d\t%s\n", processes[i].pid, processes[i].command);
    }
}

void add_process(int pid, char* command) {
    if(num_processes >= MAX_PROCESSES) {
        printf("Maximum number of processes reached.\n");
        return;
    }

    for(int i=0; i<num_processes; i++) {
        if(processes[i].pid == -1) {
            strcpy(processes[i].command, command);
            processes[i].pid = pid;
            num_processes++;
            return;
        }
    }

    printf("Error adding process.\n");
}

int main() {
    signal(SIGCHLD, sigchld_handler);

    while(1) {
        printf("Enter command to execute (or type 'exit' to quit): ");
        char command[MAX_COMMAND_LENGTH];
        fgets(command, MAX_COMMAND_LENGTH, stdin);

        if(strcmp(command, "exit") == 0) {
            break;
        }

        char* token = strtok(command, " ");
        if(token == NULL) {
            printf("Invalid command.\n");
            continue;
        }

        int pid = fork();
        if(pid == -1) {
            printf("Error forking process.\n");
            continue;
        } else if(pid == 0) {
            if(execvp(token, &token) == -1) {
                printf("Error executing command.\n");
                exit(1);
            }
        } else {
            add_process(pid, command);
        }
    }

    return 0;
}