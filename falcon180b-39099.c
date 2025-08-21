//Falcon-180B DATASET v1.0 Category: System boot optimizer ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/mman.h>
#include <sys/wait.h>
#include <sys/time.h>
#include <pthread.h>

#define MAX_PROCESSES 100
#define MAX_COMMAND_LENGTH 1000

typedef struct {
    char command[MAX_COMMAND_LENGTH];
    int pid;
} process_t;

process_t processes[MAX_PROCESSES];
int num_processes = 0;

void add_process(char *command) {
    if (num_processes >= MAX_PROCESSES) {
        printf("Error: too many processes\n");
        return;
    }

    strcpy(processes[num_processes].command, command);
    processes[num_processes].pid = fork();

    if (processes[num_processes].pid == -1) {
        printf("Error: failed to fork\n");
        return;
    }

    if (processes[num_processes].pid == 0) {
        // child process
        execlp(processes[num_processes].command, processes[num_processes].command, NULL);
        exit(1);
    }

    num_processes++;
}

void wait_for_processes() {
    for (int i = 0; i < num_processes; i++) {
        waitpid(processes[i].pid, NULL, 0);
    }
}

int main() {
    char input[MAX_COMMAND_LENGTH];

    printf("Enter commands (type 'done' when finished):\n");

    while (fgets(input, MAX_COMMAND_LENGTH, stdin)!= NULL) {
        if (strcmp(input, "done") == 0) {
            break;
        }

        add_process(input);
    }

    wait_for_processes();

    return 0;
}