//Falcon-180B DATASET v1.0 Category: System boot optimizer ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <string.h>

#define MAX_PROCESSES 10
#define MAX_PROCESS_NAME 100

typedef struct process_s {
    pid_t pid;
    char name[MAX_PROCESS_NAME];
} process_t;

void read_processes(process_t processes[MAX_PROCESSES]) {
    char path[1024];
    snprintf(path, sizeof(path), "/proc/self/task/%d/comm", getpid());
    int fd = open(path, O_RDONLY);

    if (fd == -1) {
        fprintf(stderr, "Error: failed to open %s\n", path);
        exit(1);
    }

    char name[MAX_PROCESS_NAME];
    ssize_t bytes_read = read(fd, name, sizeof(name) - 1);

    if (bytes_read <= 0) {
        fprintf(stderr, "Error: failed to read from %s\n", path);
        exit(1);
    }

    name[bytes_read] = '\0';
    strncpy(processes[0].name, name, MAX_PROCESS_NAME - 1);

    for (int i = 1; i < MAX_PROCESSES; i++) {
        snprintf(path, sizeof(path), "/proc/%d/comm", i);
        fd = open(path, O_RDONLY);

        if (fd == -1) {
            fprintf(stderr, "Error: failed to open /proc/%d/comm\n", i);
            exit(1);
        }

        bytes_read = read(fd, name, sizeof(name) - 1);

        if (bytes_read <= 0) {
            fprintf(stderr, "Error: failed to read from /proc/%d/comm\n", i);
            exit(1);
        }

        name[bytes_read] = '\0';
        strncpy(processes[i].name, name, MAX_PROCESS_NAME - 1);
    }
}

int main() {
    process_t processes[MAX_PROCESSES];
    read_processes(processes);

    int num_processes = 0;
    while (num_processes < MAX_PROCESSES && processes[num_processes].pid!= 0) {
        num_processes++;
    }

    for (int i = 0; i < num_processes; i++) {
        fprintf(stdout, "PID: %d, Name: %s\n", processes[i].pid, processes[i].name);
    }

    return 0;
}