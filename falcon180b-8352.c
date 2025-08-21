//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/wait.h>
#include <signal.h>

#define MAX_PROCESSES 50
#define MAX_COMMAND_LENGTH 80

typedef struct {
    pid_t pid;
    char command[MAX_COMMAND_LENGTH];
    int status;
} process_t;

void sigchld_handler(int signum) {
    while(waitpid(-1, NULL, WNOHANG) > 0) {
        printf("Child process terminated\n");
    }
}

int main() {
    signal(SIGCHLD, sigchld_handler);
    int num_processes = 0;
    process_t processes[MAX_PROCESSES];

    while(1) {
        printf("\nEnter command to execute (or type 'list' to view running processes): ");
        char input[MAX_COMMAND_LENGTH];
        fgets(input, MAX_COMMAND_LENGTH, stdin);

        if(strcmp(input, "list") == 0) {
            printf("\nPID\tCommand\tStatus\n");
            for(int i = 0; i < num_processes; i++) {
                printf("%d\t%s\t%d\n", processes[i].pid, processes[i].command, processes[i].status);
            }
        } else {
            char *token = strtok(input, " ");
            processes[num_processes].pid = fork();

            if(processes[num_processes].pid == -1) {
                printf("Error forking process\n");
            } else if(processes[num_processes].pid == 0) {
                processes[num_processes].status = system(input);
                exit(processes[num_processes].status);
            } else {
                processes[num_processes].status = 0;
                num_processes++;
            }
        }
    }

    return 0;
}