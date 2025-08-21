//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/stat.h>
#include <fcntl.h>

#define MAX_PROCESSES 100
#define MAX_COMMAND_LENGTH 100

typedef struct {
    pid_t pid;
    char command[MAX_COMMAND_LENGTH];
    int status;
} process_t;

void print_processes(process_t *processes, int num_processes) {
    for (int i = 0; i < num_processes; i++) {
        printf("%d - %s (status: %d)\n", processes[i].pid, processes[i].command, processes[i].status);
    }
}

int main() {
    process_t processes[MAX_PROCESSES];
    int num_processes = 0;

    while (1) {
        printf("\nEnter command to run or type 'list' to view running processes:\n");
        char input[MAX_COMMAND_LENGTH];
        fgets(input, MAX_COMMAND_LENGTH, stdin);

        if (strcmp(input, "list") == 0) {
            print_processes(processes, num_processes);
        } else {
            pid_t pid = fork();

            if (pid == 0) {
                processes[num_processes].pid = getpid();
                strncpy(processes[num_processes].command, input, MAX_COMMAND_LENGTH - 1);
                processes[num_processes].command[MAX_COMMAND_LENGTH - 1] = '\0';
                execlp(input, input, NULL);
                exit(0);
            } else if (pid < 0) {
                printf("Error forking process.\n");
            } else {
                int status;
                waitpid(pid, &status, 0);
                processes[num_processes].pid = pid;
                processes[num_processes].status = status;
                num_processes++;
            }
        }
    }

    return 0;
}