//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include <fcntl.h>

#define MAX_PROCESSES 100
#define MAX_COMMAND_LENGTH 1024

typedef struct {
    char command[MAX_COMMAND_LENGTH];
    int pid;
    int status;
} process_t;

void add_process(process_t* processes, int num_processes, char* command) {
    for (int i = 0; i < num_processes; i++) {
        if (processes[i].status == 0) {
            strncpy(processes[i].command, command, MAX_COMMAND_LENGTH);
            processes[i].pid = fork();
            if (processes[i].pid == 0) {
                execlp(processes[i].command, processes[i].command, NULL);
                exit(1);
            }
            processes[i].status = 1;
            break;
        }
    }
}

void remove_process(process_t* processes, int num_processes, int pid) {
    for (int i = 0; i < num_processes; i++) {
        if (processes[i].pid == pid && processes[i].status == 1) {
            waitpid(pid, NULL, 0);
            processes[i].status = 0;
            break;
        }
    }
}

void list_processes(process_t* processes, int num_processes) {
    printf("Process ID\tCommand\n");
    for (int i = 0; i < num_processes; i++) {
        if (processes[i].status == 1) {
            printf("%d\t%s\n", processes[i].pid, processes[i].command);
        }
    }
}

int main() {
    process_t processes[MAX_PROCESSES];
    int num_processes = 0;

    while (true) {
        printf("Enter command to add process or type 'list' to list processes or type 'exit' to quit:\n");
        char input[MAX_COMMAND_LENGTH];
        fgets(input, MAX_COMMAND_LENGTH, stdin);

        if (strcmp(input, "exit") == 0) {
            break;
        } else if (strcmp(input, "list") == 0) {
            list_processes(processes, num_processes);
        } else {
            add_process(processes, num_processes, input);
        }
    }

    return 0;
}