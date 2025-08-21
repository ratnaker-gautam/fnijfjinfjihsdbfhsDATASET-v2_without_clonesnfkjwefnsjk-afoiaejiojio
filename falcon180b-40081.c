//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: shocked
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
#define MAX_COMMAND_LENGTH 1000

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
    process_t processes[MAX_PROCESSES];
    int num_processes = 0;

    while (1) {
        print_processes(processes, num_processes);

        char input[MAX_COMMAND_LENGTH];
        printf("Enter command to run or type 'q' to quit: ");
        fgets(input, MAX_COMMAND_LENGTH, stdin);

        if (strcmp(input, "q") == 0) {
            break;
        }

        pid_t pid = fork();

        if (pid == -1) {
            printf("Error forking process\n");
        } else if (pid == 0) {
            strcpy(processes[num_processes].command, input);
            processes[num_processes].pid = getpid();
            num_processes++;

            execlp("sh", "sh", "-c", input, NULL);

            printf("Error running command\n");
            exit(1);
        } else {
            wait(NULL);
        }
    }

    return 0;
}