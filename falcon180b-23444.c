//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <dirent.h>

#define MAX_PROCESSES 100
#define MAX_COMMAND_LENGTH 100
#define MAX_OUTPUT_LENGTH 1000

typedef struct {
    pid_t pid;
    char command[MAX_COMMAND_LENGTH];
    int status;
    char output[MAX_OUTPUT_LENGTH];
} Process;

void print_processes(Process *processes, int num_processes) {
    printf("PID\tCommand\tStatus\tOutput\n");
    for (int i = 0; i < num_processes; i++) {
        printf("%d\t%s\t%d\t%s\n", processes[i].pid, processes[i].command, processes[i].status, processes[i].output);
    }
}

int launch_process(char *command) {
    pid_t pid = fork();
    if (pid == 0) {
        execlp(command, command, NULL);
        exit(1);
    } else if (pid < 0) {
        printf("Error forking process\n");
        exit(1);
    } else {
        return pid;
    }
}

int monitor_process(Process *process) {
    int status;
    waitpid(process->pid, &status, WUNTRACED);
    if (WIFEXITED(status)) {
        sprintf(process->output, "Exited with status %d", WEXITSTATUS(status));
    } else if (WIFSIGNALED(status)) {
        sprintf(process->output, "Terminated by signal %d", WTERMSIG(status));
    } else {
        strcpy(process->output, "Running");
    }
    process->status = status;
    return 1;
}

void kill_process(Process *process) {
    kill(process->pid, SIGTERM);
}

int main() {
    Process processes[MAX_PROCESSES];
    int num_processes = 0;

    while (1) {
        printf("Enter command to launch (or type 'list' to view processes): ");
        char command[MAX_COMMAND_LENGTH];
        fgets(command, MAX_COMMAND_LENGTH, stdin);

        if (strcmp(command, "list") == 0) {
            print_processes(processes, num_processes);
        } else {
            launch_process(command);
        }
    }

    return 0;
}