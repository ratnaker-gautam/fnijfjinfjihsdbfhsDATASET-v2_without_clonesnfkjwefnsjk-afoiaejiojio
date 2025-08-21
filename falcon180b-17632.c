//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/stat.h>
#include <fcntl.h>

#define MAX_PROCESSES 50
#define MAX_COMMAND_LENGTH 80

struct process {
    pid_t pid;
    int status;
    char command[MAX_COMMAND_LENGTH];
};

void print_header(void) {
    printf("PID\tCommand\tStatus\n");
}

void print_process(struct process *p) {
    printf("%d\t%s\t%d\n", p->pid, p->command, p->status);
}

int main(void) {
    struct process processes[MAX_PROCESSES];
    int num_processes = 0;

    print_header();

    while (num_processes < MAX_PROCESSES) {
        int i;
        for (i = 0; i < num_processes; i++) {
            if (processes[i].status == 0) {
                waitpid(processes[i].pid, &processes[i].status, WNOHANG);
            }
        }

        for (i = 0; i < num_processes; i++) {
            if (processes[i].status!= 0) {
                print_process(&processes[i]);
                memset(&processes[i], 0, sizeof(struct process));
                num_processes--;
                i--;
            }
        }

        char command[MAX_COMMAND_LENGTH];
        if (fgets(command, MAX_COMMAND_LENGTH, stdin)!= NULL) {
            if (num_processes < MAX_PROCESSES) {
                pid_t pid = fork();

                if (pid == 0) {
                    execlp(command, command, NULL);
                    exit(1);
                } else if (pid > 0) {
                    processes[num_processes].pid = pid;
                    strncpy(processes[num_processes].command, command, MAX_COMMAND_LENGTH);
                    num_processes++;
                }
            }
        }
    }

    return 0;
}