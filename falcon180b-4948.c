//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/stat.h>
#include <fcntl.h>

#define MAX_PROCESSES 100
#define MAX_COMMAND_LENGTH 1024

typedef struct process {
    int pid;
    char command[MAX_COMMAND_LENGTH];
} Process;

int num_processes = 0;
Process *process_list;

void add_process(int pid, char *command) {
    if (num_processes >= MAX_PROCESSES) {
        printf("Error: Reached maximum number of processes.\n");
        return;
    }

    process_list[num_processes].pid = pid;
    strncpy(process_list[num_processes].command, command, MAX_COMMAND_LENGTH);
    num_processes++;
}

void print_processes() {
    printf("Process ID | Command\n");
    for (int i = 0; i < num_processes; i++) {
        printf("%d | %s\n", process_list[i].pid, process_list[i].command);
    }
}

int main() {
    process_list = (Process *) malloc(MAX_PROCESSES * sizeof(Process));
    if (process_list == NULL) {
        printf("Error: Failed to allocate memory for process list.\n");
        return 1;
    }

    num_processes = 0;

    while (1) {
        printf("\nEnter command to filter processes or type 'list' to view all processes:\n");
        char input[MAX_COMMAND_LENGTH];
        fgets(input, MAX_COMMAND_LENGTH, stdin);

        if (strcmp(input, "list") == 0) {
            print_processes();
        } else {
            char *token = strtok(input, " ");
            while (token!= NULL) {
                if (strcmp(token, "pid") == 0) {
                    int pid;
                    token = strtok(NULL, " ");
                    sscanf(token, "%d", &pid);
                    add_process(pid, input);
                } else if (strcmp(token, "command") == 0) {
                    char *command = strtok(NULL, " ");
                    add_process(-1, command);
                }
                token = strtok(NULL, " ");
            }
        }
    }

    free(process_list);
    return 0;
}