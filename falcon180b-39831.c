//Falcon-180B DATASET v1.0 Category: System boot optimizer ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/wait.h>
#include <sys/stat.h>
#include <fcntl.h>

#define MAX_PROCESSES 100
#define MAX_COMMAND_LENGTH 1024

typedef struct {
    char command[MAX_COMMAND_LENGTH];
    int pid;
    int status;
} process_t;

process_t processes[MAX_PROCESSES];
int num_processes = 0;

void launch_process(char* command) {
    if (num_processes >= MAX_PROCESSES) {
        printf("Error: Too many processes running.\n");
        return;
    }

    process_t* process = &processes[num_processes];
    strcpy(process->command, command);
    process->pid = fork();

    if (process->pid == -1) {
        printf("Error: Failed to fork process.\n");
        return;
    } else if (process->pid == 0) {
        execlp(process->command, process->command, NULL);
        exit(1);
    }

    num_processes++;
}

void wait_for_process(int pid) {
    int status;
    waitpid(pid, &status, WUNTRACED);

    for (int i = 0; i < num_processes; i++) {
        if (processes[i].pid == pid) {
            processes[i].status = status;
            break;
        }
    }
}

void print_process_info() {
    printf("Process ID\tCommand\tStatus\n");
    for (int i = 0; i < num_processes; i++) {
        printf("%d\t%s\t%d\n", processes[i].pid, processes[i].command, processes[i].status);
    }
}

int main() {
    printf("Enter commands to launch processes (type 'info' to view process information):\n");

    char command[MAX_COMMAND_LENGTH];
    while (fgets(command, MAX_COMMAND_LENGTH, stdin)!= NULL) {
        if (strcmp(command, "info") == 0) {
            print_process_info();
        } else {
            launch_process(command);
        }
    }

    return 0;
}