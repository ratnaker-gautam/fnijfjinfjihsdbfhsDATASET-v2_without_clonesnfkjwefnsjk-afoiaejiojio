//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/stat.h>

#define MAX_COMMAND_LENGTH 1024
#define MAX_PROCESSES 100

typedef struct {
    char command[MAX_COMMAND_LENGTH];
    int pid;
    int status;
} process_t;

int num_processes = 0;
process_t processes[MAX_PROCESSES];

void add_process(char* command) {
    if (num_processes >= MAX_PROCESSES) {
        printf("Error: Too many processes!\n");
        return;
    }

    process_t* new_process = &processes[num_processes];
    strncpy(new_process->command, command, MAX_COMMAND_LENGTH);
    new_process->pid = fork();

    if (new_process->pid == 0) {
        // Child process
        execlp(command, command, NULL);
        perror("execlp");
        exit(1);
    } else if (new_process->pid == -1) {
        // Error forking
        perror("fork");
        exit(1);
    } else {
        // Parent process
        num_processes++;
    }
}

void remove_process(int pid) {
    for (int i = 0; i < num_processes; i++) {
        if (processes[i].pid == pid) {
            waitpid(pid, &processes[i].status, 0);
            num_processes--;
            for (int j = i; j < num_processes; j++) {
                processes[j] = processes[j+1];
            }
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
    add_process("pwd");
    print_processes();

    remove_process(getpid());

    print_processes();

    return 0;
}