//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/wait.h>
#include <signal.h>
#include <sys/time.h>

#define MAX_PROCESSES 100
#define MAX_COMMAND_LENGTH 1024

struct process {
    int pid;
    char command[MAX_COMMAND_LENGTH];
    int status;
    int exit_code;
    time_t start_time;
    time_t end_time;
};

int num_processes = 0;
struct process processes[MAX_PROCESSES];

void add_process(int pid, char* command) {
    if (num_processes >= MAX_PROCESSES) {
        fprintf(stderr, "Too many processes\n");
        return;
    }

    struct process* process = &processes[num_processes];
    process->pid = pid;
    strncpy(process->command, command, MAX_COMMAND_LENGTH);
    process->status = 0;
    process->exit_code = 0;
    process->start_time = time(NULL);
    process->end_time = 0;

    num_processes++;
}

void remove_process(int pid) {
    for (int i = 0; i < num_processes; i++) {
        if (processes[i].pid == pid) {
            processes[i].status = 1;
            processes[i].end_time = time(NULL);
            break;
        }
    }
}

void update_process_status() {
    for (int i = 0; i < num_processes; i++) {
        if (processes[i].status == 0) {
            int status;
            waitpid(processes[i].pid, &status, WNOHANG);

            if (status == 0) {
                continue;
            }

            processes[i].status = 1;
            processes[i].exit_code = WEXITSTATUS(status);
            processes[i].end_time = time(NULL);
        }
    }
}

void print_processes() {
    printf("PID\tCOMMAND\tSTATUS\tEXIT CODE\tTIME\n");
    for (int i = 0; i < num_processes; i++) {
        struct process* process = &processes[i];

        if (process->status == 0) {
            continue;
        }

        printf("%d\t%s\t%d\t%d\t%ld\n", process->pid, process->command, process->status, process->exit_code, process->end_time - process->start_time);
    }
}

int main() {
    signal(SIGCHLD, update_process_status);

    while (1) {
        print_processes();
        sleep(1);
    }

    return 0;
}