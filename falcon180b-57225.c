//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/ptrace.h>
#include <errno.h>
#include <sys/user.h>
#include <sys/reg.h>

#define BUF_SIZE 1024
#define MAX_PROCESSES 100

typedef struct {
    int pid;
    char name[16];
    int status;
} process_t;

void print_processes(process_t processes[], int num_processes) {
    printf("PID\tName\tStatus\n");
    for (int i = 0; i < num_processes; i++) {
        printf("%d\t%s\t%d\n", processes[i].pid, processes[i].name, processes[i].status);
    }
}

int main() {
    int num_processes = 0;
    process_t processes[MAX_PROCESSES];

    FILE *fp = fopen("/proc/self/status", "r");
    if (fp == NULL) {
        printf("Error: Failed to open /proc/self/status\n");
        exit(1);
    }

    char line[BUF_SIZE];
    while (fgets(line, BUF_SIZE, fp)!= NULL) {
        if (strncmp(line, "Name:", 5) == 0) {
            strncpy(processes[num_processes].name, line + 6, 15);
            processes[num_processes].name[15] = '\0';
        } else if (strncmp(line, "State:", 6) == 0) {
            processes[num_processes].status = atoi(line + 7);
        }
    }

    fclose(fp);

    num_processes++;
    processes[num_processes - 1].pid = getpid();
    processes[num_processes - 1].status = 0;

    print_processes(processes, num_processes);

    return 0;
}