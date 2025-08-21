//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/stat.h>
#include <fcntl.h>

#define MAX_PROCESSES 100
#define MAX_PROCESS_NAME_LENGTH 20
#define MAX_PROCESS_COMMAND_LENGTH 100

struct process {
    int pid;
    char name[MAX_PROCESS_NAME_LENGTH];
    char command[MAX_PROCESS_COMMAND_LENGTH];
};

void print_process(struct process *p) {
    printf("PID: %d\n", p->pid);
    printf("Name: %s\n", p->name);
    printf("Command: %s\n\n", p->command);
}

void read_processes(struct process *processes) {
    char proc_file[30] = "/proc/";
    int i = 0;

    strcat(proc_file, "1");
    int fd = open(proc_file, O_RDONLY);

    if (fd == -1) {
        printf("Error opening /proc/1\n");
        exit(1);
    }

    while (i < MAX_PROCESSES) {
        char link[100];
        sprintf(link, "%s/%d/exe", proc_file, getpid());
        int link_fd = open(link, O_RDONLY);

        if (link_fd == -1) {
            close(fd);
            break;
        }

        read(link_fd, processes[i].name, MAX_PROCESS_NAME_LENGTH);
        processes[i].name[MAX_PROCESS_NAME_LENGTH - 1] = '\0';
        close(link_fd);

        sprintf(processes[i].command, "ls");
        i++;
    }

    close(fd);
}

int main() {
    struct process processes[MAX_PROCESSES];
    int num_processes = 0;

    read_processes(processes);

    for (int i = 0; i < num_processes; i++) {
        print_process(&processes[i]);
    }

    return 0;
}