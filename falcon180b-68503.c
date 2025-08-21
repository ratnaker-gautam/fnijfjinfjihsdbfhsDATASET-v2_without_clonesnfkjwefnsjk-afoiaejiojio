//Falcon-180B DATASET v1.0 Category: Task Scheduler ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

#define MAX_PROCESSES 10
#define MAX_COMMAND_LENGTH 80

typedef struct {
    int pid;
    int status;
    char command[MAX_COMMAND_LENGTH];
} process_t;

int num_processes = 0;
process_t processes[MAX_PROCESSES];

void add_process(char* command) {
    if (num_processes >= MAX_PROCESSES) {
        printf("Error: maximum number of processes reached\n");
        return;
    }

    int pid = fork();
    if (pid == -1) {
        printf("Error: failed to fork\n");
        return;
    } else if (pid == 0) {
        processes[num_processes].pid = getpid();
        strncpy(processes[num_processes].command, command, MAX_COMMAND_LENGTH);
        processes[num_processes].status = 0;
        num_processes++;
        execvp(command, NULL);
        perror("execvp");
        exit(1);
    } else {
        processes[num_processes].pid = pid;
        strncpy(processes[num_processes].command, command, MAX_COMMAND_LENGTH);
        num_processes++;
    }
}

void remove_process(int pid) {
    int i;
    for (i = 0; i < num_processes; i++) {
        if (processes[i].pid == pid) {
            waitpid(pid, &processes[i].status, 0);
            processes[i].pid = 0;
            processes[i].status = 0;
            num_processes--;
            break;
        }
    }
}

void print_processes() {
    printf("PID\tStatus\tCommand\n");
    for (int i = 0; i < num_processes; i++) {
        printf("%d\t%d\t%s\n", processes[i].pid, processes[i].status, processes[i].command);
    }
}

int main() {
    add_process("sleep 5");
    add_process("ls");
    add_process("sleep 10");

    print_processes();

    remove_process(getpid());

    print_processes();

    return 0;
}