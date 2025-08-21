//Falcon-180B DATASET v1.0 Category: System boot optimizer ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

#define MAX_PROCESSES 10
#define MAX_COMMAND_LEN 80

typedef struct {
    char command[MAX_COMMAND_LEN];
    int pid;
    int status;
} process_t;

void launch_process(process_t *process) {
    pid_t child_pid = fork();

    if (child_pid == 0) {
        // Child process
        execlp(process->command, process->command, NULL);
        exit(1);
    } else if (child_pid < 0) {
        // Fork failed
        perror("fork");
        exit(1);
    } else {
        // Parent process
        process->pid = child_pid;
        process->status = 0;
    }
}

void wait_for_process(process_t *process) {
    int status;
    waitpid(process->pid, &status, 0);
    process->status = status;
}

int main() {
    process_t processes[MAX_PROCESSES];
    int num_processes = 0;

    while (num_processes < MAX_PROCESSES) {
        printf("Enter command (or press enter to launch): ");
        fgets(processes[num_processes].command, MAX_COMMAND_LEN, stdin);
        processes[num_processes].command[strcspn(processes[num_processes].command, "\n")] = '\0';

        if (processes[num_processes].command[0] == '\0') {
            launch_process(&processes[num_processes]);
            num_processes++;
        }
    }

    for (int i = 0; i < num_processes; i++) {
        wait_for_process(&processes[i]);
        printf("Process %d exited with status %d\n", processes[i].pid, processes[i].status);
    }

    return 0;
}