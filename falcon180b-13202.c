//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <sys/wait.h>
#include <signal.h>

#define MAX_PROCESSES 100
#define MAX_COMMAND_LENGTH 1024

typedef struct process {
    int pid;
    char command[MAX_COMMAND_LENGTH];
} Process;

void print_processes(Process *processes, int num_processes) {
    printf("PID\tCommand\n");
    for (int i = 0; i < num_processes; i++) {
        printf("%d\t%s\n", processes[i].pid, processes[i].command);
    }
}

int main() {
    Process processes[MAX_PROCESSES];
    int num_processes = 0;

    while (1) {
        printf("Enter command to search for processes (or type 'q' to quit): ");
        char input[MAX_COMMAND_LENGTH];
        fgets(input, MAX_COMMAND_LENGTH, stdin);

        if (strcmp(input, "q") == 0) {
            break;
        }

        FILE *fp;
        char line[MAX_COMMAND_LENGTH];
        fp = popen(input, "r");
        if (fp == NULL) {
            printf("Error: Failed to execute command.\n");
            continue;
        }

        while (fgets(line, MAX_COMMAND_LENGTH, fp)!= NULL) {
            int pos = 0;
            char *token = strtok(line, " ");
            while (token!= NULL) {
                if (pos >= MAX_COMMAND_LENGTH - 1) {
                    break;
                }
                strncat(processes[num_processes].command, token, MAX_COMMAND_LENGTH - pos - 1);
                pos += strlen(token) + 1;
                token = strtok(NULL, " ");
            }
            processes[num_processes].pid = atoi(line);
            num_processes++;
        }

        pclose(fp);

        if (num_processes > 0) {
            print_processes(processes, num_processes);
        }
    }

    return 0;
}