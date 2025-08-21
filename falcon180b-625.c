//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/stat.h>
#include <fcntl.h>

#define MAX_LINE 1024
#define MAX_PROCESSES 50

typedef struct process {
    pid_t pid;
    char name[MAX_LINE];
    int status;
} Process;

void read_processes(Process *processes, int count) {
    char path[MAX_LINE];
    sprintf(path, "/proc/%d/cmdline", processes[0].pid);
    int fd = open(path, O_RDONLY);
    if (fd == -1) {
        perror("open");
        return;
    }
    char line[MAX_LINE];
    memset(line, 0, MAX_LINE);
    read(fd, line, MAX_LINE);
    close(fd);
    strncpy(processes[0].name, line, MAX_LINE);
    for (int i = 1; i < count; i++) {
        sprintf(path, "/proc/%d/cmdline", processes[i].pid);
        fd = open(path, O_RDONLY);
        if (fd == -1) {
            perror("open");
            return;
        }
        memset(line, 0, MAX_LINE);
        read(fd, line, MAX_LINE);
        close(fd);
        strncpy(processes[i].name, line, MAX_LINE);
    }
}

void print_processes(Process *processes, int count) {
    for (int i = 0; i < count; i++) {
        printf("%d: %s\n", processes[i].pid, processes[i].name);
    }
}

int main() {
    Process processes[MAX_PROCESSES];
    int count = 0;
    while (count < MAX_PROCESSES) {
        int pid = fork();
        if (pid == -1) {
            perror("fork");
            return 1;
        } else if (pid == 0) {
            break;
        } else {
            processes[count].pid = pid;
            count++;
        }
    }
    read_processes(processes, count);
    print_processes(processes, count);
    for (int i = 0; i < count; i++) {
        int status;
        waitpid(processes[i].pid, &status, WNOHANG);
        processes[i].status = status;
    }
    print_processes(processes, count);
    return 0;
}