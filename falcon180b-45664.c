//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <sys/wait.h>

#define MAX_PROCESSES 100
#define MAX_COMMAND_LENGTH 1024

typedef struct {
    int pid;
    char command[MAX_COMMAND_LENGTH];
} process_t;

void print_processes(process_t *processes, int num_processes) {
    printf("PID\tCommand\n");
    for (int i = 0; i < num_processes; i++) {
        printf("%d\t%s\n", processes[i].pid, processes[i].command);
    }
}

int main() {
    char input_buffer[MAX_COMMAND_LENGTH];
    process_t processes[MAX_PROCESSES];
    int num_processes = 0;

    while (1) {
        printf("Enter a command to search for processes or type 'q' to quit: ");
        fgets(input_buffer, MAX_COMMAND_LENGTH, stdin);

        if (strcmp(input_buffer, "q") == 0) {
            break;
        }

        int input_length = strlen(input_buffer) - 1; // remove newline character
        if (input_length > MAX_COMMAND_LENGTH - 1) {
            printf("Command too long.\n");
            continue;
        }

        strcpy(processes[num_processes].command, input_buffer);
        processes[num_processes].pid = fork();

        if (processes[num_processes].pid == -1) {
            printf("Error forking process.\n");
        } else if (processes[num_processes].pid == 0) {
            execlp(processes[num_processes].command, processes[num_processes].command, NULL);
            perror("execlp");
            exit(1);
        } else {
            num_processes++;
        }
    }

    print_processes(processes, num_processes);

    for (int i = 0; i < num_processes; i++) {
        wait(NULL);
    }

    return 0;
}