//Code Llama-13B DATASET v1.0 Category: System process viewer ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

#define MAX_PROCESSES 100
#define MAX_CMD_LEN 256

struct process {
    char name[MAX_CMD_LEN];
    pid_t pid;
};

void print_processes(struct process processes[], int n_processes) {
    printf("PID\tName\n");
    for (int i = 0; i < n_processes; i++) {
        printf("%d\t%s\n", processes[i].pid, processes[i].name);
    }
}

void run_process(char* cmd) {
    pid_t pid = fork();
    if (pid == 0) {
        execl(cmd, NULL);
    } else {
        wait(NULL);
    }
}

int main() {
    struct process processes[MAX_PROCESSES];
    int n_processes = 0;

    char cmd[MAX_CMD_LEN];
    while (1) {
        printf("Enter a command: ");
        fgets(cmd, MAX_CMD_LEN, stdin);
        if (strcmp(cmd, "exit") == 0) {
            break;
        }
        run_process(cmd);
        processes[n_processes].pid = getpid();
        strcpy(processes[n_processes].name, cmd);
        n_processes++;
    }

    print_processes(processes, n_processes);

    return 0;
}