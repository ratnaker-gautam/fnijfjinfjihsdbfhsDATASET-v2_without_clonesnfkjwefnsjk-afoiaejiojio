//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <errno.h>

#define MAX_PROCESSES 1000

typedef struct {
    char name[20];
    int pid;
    int status;
} process_t;

int num_processes = 0;
process_t processes[MAX_PROCESSES];

void add_process(char* name, int pid) {
    num_processes++;
    strncpy(processes[num_processes-1].name, name, 20);
    processes[num_processes-1].pid = pid;
    processes[num_processes-1].status = 0;
}

void remove_process(int pid) {
    int i;
    for (i=0; i<num_processes; i++) {
        if (processes[i].pid == pid) {
            processes[i].status = 1;
            break;
        }
    }
}

void update_processes() {
    int i;
    for (i=0; i<num_processes; i++) {
        if (processes[i].status == 0) {
            char cmd[100];
            sprintf(cmd, "ps -p %d -o comm=", processes[i].pid);
            FILE* fp = popen(cmd, "r");
            if (fp == NULL) {
                strncpy(processes[i].name, "Unknown", 20);
            } else {
                fscanf(fp, "%s", processes[i].name);
                pclose(fp);
            }
        }
    }
}

void print_processes() {
    int i;
    for (i=0; i<num_processes; i++) {
        printf("%-20s %d\n", processes[i].name, processes[i].pid);
    }
}

int main() {
    char input[100];
    while (1) {
        printf("Enter command: ");
        fgets(input, 100, stdin);
        if (strcmp(input, "exit") == 0) {
            break;
        } else if (strcmp(input, "list") == 0) {
            print_processes();
        } else if (strcmp(input, "add") == 0) {
            char name[20];
            int pid;
            printf("Enter process name: ");
            fgets(name, 20, stdin);
            printf("Enter process ID: ");
            scanf("%d", &pid);
            add_process(name, pid);
        } else if (strcmp(input, "remove") == 0) {
            int pid;
            printf("Enter process ID: ");
            scanf("%d", &pid);
            remove_process(pid);
        }
    }
    return 0;
}