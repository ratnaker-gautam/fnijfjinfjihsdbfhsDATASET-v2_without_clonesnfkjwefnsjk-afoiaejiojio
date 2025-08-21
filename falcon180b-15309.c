//Falcon-180B DATASET v1.0 Category: RAM usage monitor ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#define BUFFER_SIZE 1024

typedef struct {
    char process_name[64];
    int pid;
    int memory_usage;
} Process;

void read_process_info(Process* process, int fd) {
    char buffer[BUFFER_SIZE];
    char* token;
    int bytes_read = 0;

    while ((bytes_read = read(fd, buffer, BUFFER_SIZE)) > 0) {
        buffer[bytes_read] = '\0';
        token = strtok(buffer, " ");
        strcpy(process->process_name, token);
        token = strtok(NULL, " ");
        process->pid = atoi(token);
        token = strtok(NULL, " ");
        process->memory_usage = atoi(token);
    }
}

void print_process_info(Process process) {
    printf("Process Name: %s\n", process.process_name);
    printf("PID: %d\n", process.pid);
    printf("Memory Usage: %d\n", process.memory_usage);
}

int main() {
    char file_path[256];
    strcpy(file_path, "/proc/self/status");

    int fd = open(file_path, O_RDONLY);
    if (fd == -1) {
        printf("Error opening file.\n");
        exit(1);
    }

    Process process;
    read_process_info(&process, fd);
    print_process_info(process);

    close(fd);

    return 0;
}