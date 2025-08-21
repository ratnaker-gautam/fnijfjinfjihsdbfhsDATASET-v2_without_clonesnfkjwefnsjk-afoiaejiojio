//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: careful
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

typedef struct process {
    pid_t pid;
    char command[MAX_COMMAND_LENGTH];
    int status;
} Process;

Process processes[MAX_PROCESSES];
int num_processes = 0;

void sigchld_handler(int signum) {
    while (waitpid(0, NULL, WNOHANG) > 0) {
        int i;
        for (i = 0; i < num_processes; i++) {
            if (processes[i].pid == waitpid(0, NULL, WNOHANG)) {
                processes[i].status = WEXITSTATUS(waitpid(processes[i].pid, NULL, WNOHANG));
                break;
            }
        }
    }
}

void print_processes() {
    printf("PID\tCommand\tStatus\n");
    for (int i = 0; i < num_processes; i++) {
        printf("%d\t%s\t%d\n", processes[i].pid, processes[i].command, processes[i].status);
    }
}

int main() {
    signal(SIGCHLD, sigchld_handler);

    while (1) {
        print_processes();
        sleep(1);
    }

    return 0;
}