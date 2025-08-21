//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <sys/wait.h>
#include <signal.h>

#define MAX_PROCESSES 100

struct process {
    int pid;
    char command[80];
};

int num_processes = 0;
struct process processes[MAX_PROCESSES];

void sigchld_handler(int signum) {
    while (waitpid(-1, NULL, WNOHANG) > 0) {
        for (int i = 0; i < num_processes; i++) {
            if (processes[i].pid == -1) {
                processes[i].pid = 0;
                strcpy(processes[i].command, "");
            }
        }
        num_processes--;
    }
}

void update_processes() {
    FILE *procfile;
    char line[80];
    procfile = fopen("/proc/self/status", "r");
    if (procfile!= NULL) {
        while (fgets(line, sizeof(line), procfile)!= NULL) {
            if (strstr(line, "Name:")!= NULL) {
                strcpy(processes[num_processes].command, line + 6);
            }
        }
        fclose(procfile);
    }
}

void list_processes() {
    for (int i = 0; i < num_processes; i++) {
        printf("%d: %s\n", processes[i].pid, processes[i].command);
    }
}

int main() {
    signal(SIGCHLD, sigchld_handler);

    while (1) {
        list_processes();
        update_processes();
        sleep(1);
    }

    return 0;
}