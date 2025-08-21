//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <dirent.h>
#include <errno.h>
#include <signal.h>
#include <sys/ioctl.h>

#define MAX_PROCESSES 1024
#define MAX_COMMAND_LENGTH 1024

typedef struct {
    pid_t pid;
    char command[MAX_COMMAND_LENGTH];
} process_t;

int num_processes = 0;
process_t processes[MAX_PROCESSES];

void add_process(pid_t pid, char* command) {
    if (num_processes >= MAX_PROCESSES) {
        printf("Too many processes\n");
        return;
    }

    process_t* new_process = &processes[num_processes];
    new_process->pid = pid;
    strncpy(new_process->command, command, MAX_COMMAND_LENGTH);
    num_processes++;
}

void remove_process(pid_t pid) {
    for (int i = 0; i < num_processes; i++) {
        if (processes[i].pid == pid) {
            num_processes--;
            for (int j = i; j < num_processes; j++) {
                processes[j] = processes[j + 1];
            }
            break;
        }
    }
}

void print_processes() {
    printf("PID\tCOMMAND\n");
    for (int i = 0; i < num_processes; i++) {
        printf("%d\t%s\n", processes[i].pid, processes[i].command);
    }
}

int main() {
    signal(SIGCHLD, SIG_IGN);

    while (1) {
        print_processes();
        sleep(1);
    }

    return 0;
}