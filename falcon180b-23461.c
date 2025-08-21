//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/mman.h>

#define MAX_PROCESSES 100
#define MAX_LINE_LENGTH 1024

typedef struct process {
    pid_t pid;
    char name[MAX_LINE_LENGTH];
    int is_running;
} Process;

int num_processes = 0;
Process processes[MAX_PROCESSES];

void print_help() {
    printf("Usage:./process_viewer <process_name>\n");
}

int find_process_by_name(char *name) {
    int i;
    for (i = 0; i < num_processes; i++) {
        if (strcmp(processes[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

int is_process_running(pid_t pid) {
    int status;
    waitpid(pid, &status, WNOHANG);
    return (status == 0);
}

int main(int argc, char **argv) {
    if (argc < 2) {
        print_help();
        return 1;
    }

    char *process_name = argv[1];
    int process_index = find_process_by_name(process_name);

    if (process_index == -1) {
        printf("Process '%s' not found.\n", process_name);
        return 1;
    }

    processes[process_index].is_running = is_process_running(processes[process_index].pid);

    printf("Process '%s':\n", processes[process_index].name);
    printf("PID: %d\n", processes[process_index].pid);
    printf("Is running: %s\n", processes[process_index].is_running? "Yes" : "No");

    return 0;
}