//Falcon-180B DATASET v1.0 Category: Task Scheduler ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <string.h>

#define MAX_PROCESSES 10
#define MAX_COMMANDS 100

typedef struct {
    int pid;
    int status;
    char command[MAX_COMMANDS];
} process_t;

process_t processes[MAX_PROCESSES];
int num_processes = 0;

void add_process(char* command) {
    if (num_processes >= MAX_PROCESSES) {
        printf("Error: Too many processes running.\n");
        return;
    }

    process_t* new_process = &processes[num_processes];
    new_process->pid = fork();

    if (new_process->pid == -1) {
        printf("Error: Fork failed.\n");
        return;
    } else if (new_process->pid == 0) {
        dup2(0, 0);
        dup2(1, 1);
        dup2(2, 2);
        execlp(command, command, NULL);
        exit(1);
    } else {
        new_process->status = 0;
        strcpy(new_process->command, command);
        num_processes++;
    }
}

void remove_process(int pid) {
    int i;
    for (i = 0; i < num_processes; i++) {
        if (processes[i].pid == pid) {
            waitpid(pid, &processes[i].status, 0);
            num_processes--;
            break;
        }
    }
}

void list_processes() {
    printf("Processes:\n");
    for (int i = 0; i < num_processes; i++) {
        printf("%d: %s (Status: %d)\n", processes[i].pid, processes[i].command, processes[i].status);
    }
}

int main() {
    add_process("ls");
    add_process("sleep 5");
    add_process("echo Hello, world!");

    list_processes();

    remove_process(processes[0].pid);

    list_processes();

    return 0;
}