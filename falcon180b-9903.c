//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <sys/wait.h>
#include <signal.h>

#define MAX_PROCESSES 50
#define MAX_COMMAND_LENGTH 100
#define MAX_ARGS 10

typedef struct {
    int pid;
    char command[MAX_COMMAND_LENGTH];
    int num_args;
    char args[MAX_ARGS][MAX_COMMAND_LENGTH];
} process_info_t;

int num_processes = 0;
process_info_t processes[MAX_PROCESSES];

void add_process(int pid, const char* command, int num_args, char* args[]) {
    if (num_processes >= MAX_PROCESSES) {
        return;
    }

    process_info_t* info = &processes[num_processes];
    info->pid = pid;
    strcpy(info->command, command);
    info->num_args = num_args;

    for (int i = 0; i < num_args; i++) {
        strcpy(info->args[i], args[i]);
    }

    num_processes++;
}

void remove_process(int pid) {
    for (int i = 0; i < num_processes; i++) {
        if (processes[i].pid == pid) {
            for (int j = i; j < num_processes - 1; j++) {
                processes[j] = processes[j + 1];
            }

            num_processes--;
            return;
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
    signal(SIGCHLD, SIG_IGN);

    while (1) {
        print_processes();
        sleep(1);
    }

    return 0;
}