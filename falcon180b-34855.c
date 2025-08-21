//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#define MAX_PROCESSES 1000
#define MAX_PROCESS_NAME_LENGTH 50

typedef struct {
    char name[MAX_PROCESS_NAME_LENGTH];
    int pid;
    int status;
} process_t;

int process_count = 0;
process_t processes[MAX_PROCESSES];

void update_process_list() {
    char path[100];
    sprintf(path, "/proc/%d/cmdline", getpid());
    FILE *fp = fopen(path, "r");
    if (fp == NULL) return;
    char buf[100];
    fgets(buf, sizeof(buf), fp);
    strcpy(processes[process_count].name, buf);
    processes[process_count].pid = getpid();
    processes[process_count].status = 1;
    fclose(fp);
    process_count++;
}

void print_process_list() {
    printf("PID\tName\tStatus\n");
    for (int i = 0; i < process_count; i++) {
        printf("%d\t%s\t%d\n", processes[i].pid, processes[i].name, processes[i].status);
    }
}

int main() {
    printf("System Process Viewer\n");
    while (1) {
        update_process_list();
        print_process_list();
        sleep(1);
    }
    return 0;
}