//Falcon-180B DATASET v1.0 Category: Task Scheduler ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

#define MAX_PROCESSES 10
#define MAX_COMMANDS 100

typedef struct {
    int pid;
    char *command;
    int status;
} process_t;

process_t processes[MAX_PROCESSES];
int num_processes = 0;

void add_process(char *command) {
    if (num_processes >= MAX_PROCESSES) {
        printf("Error: Too many processes.\n");
        return;
    }

    int pid = fork();
    if (pid == -1) {
        printf("Error: Fork failed.\n");
        return;
    } else if (pid == 0) {
        execlp(command, command, NULL);
        exit(1);
    }

    processes[num_processes].pid = pid;
    processes[num_processes].command = command;
    processes[num_processes].status = 0;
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
    add_process("sleep 10");
    add_process("ls");

    print_processes();

    remove_process(getpid());

    print_processes();

    return 0;
}