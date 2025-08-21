//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#define MAX_LINE_LENGTH 1024

typedef struct {
    int pid;
    char name[MAX_LINE_LENGTH];
} process;

void get_processes(process *procs, int max_procs) {
    char procfile[MAX_LINE_LENGTH];
    sprintf(procfile, "/proc/self/task/%d/comm", getpid());

    FILE *fp = fopen(procfile, "r");
    if (fp == NULL) {
        printf("Error opening process file\n");
        exit(1);
    }

    char line[MAX_LINE_LENGTH];
    int count = 0;
    while (fgets(line, MAX_LINE_LENGTH, fp)!= NULL) {
        if (count >= max_procs) {
            break;
        }

        line[strcspn(line, "\n")] = '\0';
        procs[count].pid = atoi(line);
        sprintf(procs[count].name, "%s", line);
        count++;
    }

    fclose(fp);
}

void print_processes(process *procs, int num_procs) {
    printf("Process ID\tProcess Name\n");
    for (int i = 0; i < num_procs; i++) {
        printf("%d\t%s\n", procs[i].pid, procs[i].name);
    }
}

int main() {
    int max_procs = 10;
    process procs[max_procs];

    get_processes(procs, max_procs);
    print_processes(procs, max_procs);

    return 0;
}