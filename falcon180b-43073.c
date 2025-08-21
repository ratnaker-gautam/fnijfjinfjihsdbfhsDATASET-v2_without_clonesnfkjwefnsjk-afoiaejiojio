//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <string.h>

#define MAX_PROCESSES 100

typedef struct {
    int pid;
    char name[20];
    int status;
} process;

void get_processes(process* procs) {
    int count = 0;
    FILE* fp;
    char line[100];
    fp = fopen("/proc/self/task/", "r");
    if (fp == NULL) {
        printf("Error opening task file\n");
        exit(1);
    }
    while (fgets(line, sizeof(line), fp)!= NULL) {
        if (count >= MAX_PROCESSES) {
            printf("Maximum number of processes reached\n");
            break;
        }
        int i = 0;
        while (line[i]!= '\t' && line[i]!= '\n') {
            procs[count].name[i] = line[i];
            i++;
        }
        procs[count].name[i] = '\0';
        procs[count].pid = atoi(line);
        procs[count].status = 1;
        count++;
    }
    fclose(fp);
}

void display_processes(process* procs, int count) {
    printf("Process ID\tProcess Name\tStatus\n");
    for (int i = 0; i < count; i++) {
        printf("%d\t%s\t%d\n", procs[i].pid, procs[i].name, procs[i].status);
    }
}

int main() {
    process procs[MAX_PROCESSES];
    int count = 0;
    get_processes(procs);
    display_processes(procs, count);
    return 0;
}