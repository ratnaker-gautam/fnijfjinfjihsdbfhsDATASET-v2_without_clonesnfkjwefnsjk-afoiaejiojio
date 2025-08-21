//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <sys/mman.h>
#include <string.h>
#include <errno.h>

#define MAX_PROCESSES 1024
#define MAX_PROCESS_NAME_LENGTH 64

typedef struct {
    pid_t pid;
    char name[MAX_PROCESS_NAME_LENGTH];
    int status;
    int exit_code;
} Process;

int main() {
    int num_processes = 0;
    Process processes[MAX_PROCESSES];

    while (num_processes < MAX_PROCESSES) {
        Process *process = &processes[num_processes];
        if (read_process(process) == -1) {
            break;
        }
        num_processes++;
    }

    for (int i = 0; i < num_processes; i++) {
        printf("PID: %d\n", processes[i].pid);
        printf("Name: %s\n", processes[i].name);
        printf("Status: %d\n", processes[i].status);
        printf("Exit Code: %d\n\n", processes[i].exit_code);
    }

    return 0;
}

int read_process(Process *process) {
    char path[MAX_PROCESS_NAME_LENGTH];
    snprintf(path, MAX_PROCESS_NAME_LENGTH, "/proc/%d/cmdline", process->pid);

    int fd = open(path, O_RDONLY);
    if (fd == -1) {
        perror("open");
        return -1;
    }

    process->pid = process->pid;
    if (readlink(path, process->name, MAX_PROCESS_NAME_LENGTH - 1) == -1) {
        perror("readlink");
        return -1;
    }
    process->name[MAX_PROCESS_NAME_LENGTH - 1] = '\0';

    close(fd);
    return 0;
}