//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <sys/wait.h>

#define MAX_PROCESSES 100
#define MAX_COMMAND_LENGTH 80

typedef struct {
    char name[MAX_COMMAND_LENGTH];
    int pid;
    int status;
} process_t;

void print_processes(process_t *processes, int num_processes) {
    printf("Processes:\n");
    for (int i = 0; i < num_processes; i++) {
        printf("%-20s %-6d %-6d\n", processes[i].name, processes[i].pid, processes[i].status);
    }
}

int main() {
    process_t processes[MAX_PROCESSES];
    int num_processes = 0;
    char input[MAX_COMMAND_LENGTH];

    printf("Welcome to the Sherlock Holmes Process Viewer!\n");
    printf("Enter a command to start a process or type 'list' to view running processes:\n");

    while (1) {
        fgets(input, MAX_COMMAND_LENGTH, stdin);
        if (strcmp(input, "list") == 0) {
            print_processes(processes, num_processes);
        } else {
            pid_t pid = fork();
            if (pid == 0) {
                processes[num_processes].pid = getpid();
                strcpy(processes[num_processes].name, input);
                execlp("sh", "sh", "-c", input, NULL);
                exit(0);
            } else {
                waitpid(pid, &processes[num_processes].status, 0);
                num_processes++;
            }
        }
    }

    return 0;
}