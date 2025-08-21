//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <sys/wait.h>
#include <signal.h>

#define MAX_PROCESSES 1000
#define MAX_COMMAND_LENGTH 1024

typedef struct {
    pid_t pid;
    char command[MAX_COMMAND_LENGTH];
} process_t;

int num_processes = 0;
process_t processes[MAX_PROCESSES];

void add_process(pid_t pid, char* command) {
    if (num_processes >= MAX_PROCESSES) {
        printf("Error: Too many processes!\n");
        return;
    }

    process_t* new_process = &processes[num_processes];
    new_process->pid = pid;
    strncpy(new_process->command, command, MAX_COMMAND_LENGTH - 1);
    new_process->command[MAX_COMMAND_LENGTH - 1] = '\0';

    num_processes++;
}

void remove_process(pid_t pid) {
    int i;
    for (i = 0; i < num_processes; i++) {
        if (processes[i].pid == pid) {
            memmove(&processes[i], &processes[i + 1], sizeof(process_t) * (num_processes - i - 1));
            num_processes--;
            break;
        }
    }
}

void print_processes() {
    printf("PID\tCommand\n");
    for (int i = 0; i < num_processes; i++) {
        printf("%d\t%s\n", processes[i].pid, processes[i].command);
    }
}

int main() {
    signal(SIGINT, SIG_IGN);

    char input[MAX_COMMAND_LENGTH];
    while (fgets(input, MAX_COMMAND_LENGTH, stdin)!= NULL) {
        char* command = strtok(input, " ");
        if (command == NULL) {
            continue;
        }

        if (strcmp(command, "add") == 0) {
            pid_t pid = atoi(strtok(NULL, " "));
            char* process_command = strtok(NULL, " ");
            add_process(pid, process_command);
        } else if (strcmp(command, "remove") == 0) {
            pid_t pid = atoi(strtok(NULL, " "));
            remove_process(pid);
        } else if (strcmp(command, "list") == 0) {
            print_processes();
        }
    }

    return 0;
}