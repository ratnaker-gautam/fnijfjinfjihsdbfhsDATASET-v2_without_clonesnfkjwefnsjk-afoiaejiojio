//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/wait.h>
#include <string.h>

#define MAX_PROCESSES 100
#define MAX_COMMAND_LENGTH 256

typedef struct {
    char command[MAX_COMMAND_LENGTH];
    pid_t pid;
    int status;
} process_t;

int num_processes = 0;
process_t processes[MAX_PROCESSES];

void add_process(char* command) {
    if (num_processes >= MAX_PROCESSES) {
        printf("Error: Maximum number of processes reached.\n");
        return;
    }

    process_t* new_process = &processes[num_processes];
    strcpy(new_process->command, command);
    new_process->pid = fork();

    if (new_process->pid == 0) {
        execlp(command, command, NULL);
        exit(1);
    } else if (new_process->pid < 0) {
        printf("Error: Fork failed.\n");
        exit(1);
    }

    num_processes++;
}

void remove_process(int pid) {
    for (int i = 0; i < num_processes; i++) {
        if (processes[i].pid == pid) {
            waitpid(pid, &processes[i].status, WNOHANG);
            processes[i] = processes[num_processes - 1];
            num_processes--;
            break;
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
    add_process("ls");
    add_process("sleep 5");
    add_process("echo Hello, world!");

    print_processes();

    remove_process(getpid());

    print_processes();

    return 0;
}