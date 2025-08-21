//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <errno.h>
#include <sys/wait.h>

#define MAX_PROCESSES 1024

typedef struct {
    int pid;
    char name[32];
} process_t;

void read_processes(process_t *processes, int count) {
    char path[64];
    sprintf(path, "/proc/%d/cmdline", getpid());
    int fd = open(path, O_RDONLY);
    if (fd == -1) {
        printf("Error: Failed to open %s\n", path);
        exit(1);
    }

    char buffer[1024];
    int bytes_read = read(fd, buffer, sizeof(buffer));
    if (bytes_read == -1) {
        printf("Error: Failed to read from %s\n", path);
        exit(1);
    }

    char *token = strtok(buffer, "\0");
    while (token!= NULL && count > 0) {
        strncpy(processes[count - 1].name, token, sizeof(processes[count - 1].name) - 1);
        processes[count - 1].name[sizeof(processes[count - 1].name) - 1] = '\0';
        count--;
        token = strtok(NULL, "\0");
    }

    close(fd);
}

void print_processes(process_t *processes, int count) {
    for (int i = 0; i < count; i++) {
        printf("%d: %s\n", processes[i].pid, processes[i].name);
    }
}

int main() {
    process_t processes[MAX_PROCESSES];
    int count = 0;

    read_processes(processes, MAX_PROCESSES);
    print_processes(processes, count);

    return 0;
}