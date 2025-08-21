//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <errno.h>
#include <signal.h>

#define MAX_PROCESSES 100

typedef struct {
    int pid;
    char name[20];
    int status;
} process_t;

process_t processes[MAX_PROCESSES];
int num_processes = 0;

void add_process(int pid, char *name) {
    if (num_processes >= MAX_PROCESSES) {
        printf("Error: Maximum number of processes reached\n");
        return;
    }

    processes[num_processes].pid = pid;
    strncpy(processes[num_processes].name, name, 20);
    processes[num_processes].status = 0;

    num_processes++;
}

void remove_process(int pid) {
    int i;

    for (i = 0; i < num_processes; i++) {
        if (processes[i].pid == pid) {
            processes[i].status = 1;
            break;
        }
    }
}

void update_processes() {
    int i;

    for (i = 0; i < num_processes; i++) {
        if (processes[i].status == 1) {
            remove_process(processes[i].pid);
            i--;
        }
    }

    num_processes = 0;

    FILE *fp;
    char line[100];
    char *token;

    fp = popen("ps -e", "r");

    if (fp == NULL) {
        printf("Error: Failed to execute ps command\n");
        return;
    }

    while (fgets(line, 100, fp)!= NULL) {
        token = strtok(line, " ");

        if (token!= NULL) {
            add_process(atoi(token), line);
        }
    }

    pclose(fp);
}

void signal_handler(int signum) {
    update_processes();
}

int main() {
    signal(SIGINT, signal_handler);

    while (1) {
        system("clear");

        printf("Processes:\n");

        int i;
        for (i = 0; i < num_processes; i++) {
            printf("%d - %s\n", processes[i].pid, processes[i].name);
        }

        printf("\nPress Ctrl-C to exit\n");
        sleep(1);
    }

    return 0;
}