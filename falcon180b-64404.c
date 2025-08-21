//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/wait.h>
#include <signal.h>

#define MAX_PROCESSES 100
#define MAX_COMMAND_LENGTH 512

typedef struct process {
    pid_t pid;
    char command[MAX_COMMAND_LENGTH];
    int status;
} process_t;

void print_process(process_t *process) {
    printf("PID: %d\n", process->pid);
    printf("Command: %s\n", process->command);
    printf("Status: %d\n\n", process->status);
}

int main() {
    process_t processes[MAX_PROCESSES];
    int num_processes = 0;
    char input[MAX_COMMAND_LENGTH];

    while(1) {
        printf("Enter a command to run (or type 'exit' to quit): ");
        fgets(input, MAX_COMMAND_LENGTH, stdin);

        if(strcmp(input, "exit") == 0) {
            break;
        }

        pid_t pid = fork();

        if(pid == -1) {
            perror("fork");
            continue;
        } else if(pid == 0) {
            execlp(input, input, NULL);
            perror("execlp");
            exit(1);
        } else {
            processes[num_processes].pid = pid;
            strncpy(processes[num_processes].command, input, MAX_COMMAND_LENGTH);
            processes[num_processes].status = 0;
            num_processes++;
        }
    }

    for(int i = 0; i < num_processes; i++) {
        waitpid(processes[i].pid, &processes[i].status, 0);
        print_process(&processes[i]);
    }

    return 0;
}