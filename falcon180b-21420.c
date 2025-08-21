//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <sys/wait.h>
#include <signal.h>
#include <errno.h>

#define MAX_PROCESSES 50
#define MAX_NAME_LENGTH 50

typedef struct {
    int pid;
    char name[MAX_NAME_LENGTH];
    int status;
    int exitcode;
    int cpu_time;
    int mem_usage;
} process_t;

int num_processes = 0;
process_t processes[MAX_PROCESSES];

void sigchld_handler(int signum) {
    int status;
    pid_t pid = waitpid(-1, &status, WNOHANG);

    if (pid > 0) {
        int i;
        for (i = 0; i < num_processes; i++) {
            if (processes[i].pid == pid) {
                processes[i].status = status;
                break;
            }
        }
    }
}

void read_processes() {
    char path[1024];
    snprintf(path, sizeof(path), "/proc/%d/cmdline", getpid());

    FILE *file = fopen(path, "r");
    if (file == NULL) {
        strcpy(processes[num_processes].name, "Program");
    } else {
        char cmdline[1024];
        fgets(cmdline, sizeof(cmdline), file);
        processes[num_processes].name[0] = '\0';
        strncat(processes[num_processes].name, cmdline, MAX_NAME_LENGTH - 1);
    }

    num_processes++;
}

void init() {
    signal(SIGCHLD, sigchld_handler);

    read_processes();
}

void print_processes() {
    printf("PID\tName\tStatus\tExit Code\tCPU Time\tMemory Usage\n");

    for (int i = 0; i < num_processes; i++) {
        printf("%d\t%s\t%d\t%d\t%d\t%d\n", processes[i].pid, processes[i].name, processes[i].status, processes[i].exitcode, processes[i].cpu_time, processes[i].mem_usage);
    }
}

int main() {
    init();

    while (1) {
        printf("Press any key to refresh...\n");
        char c = getchar();
        print_processes();
    }

    return 0;
}