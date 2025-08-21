//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PROCESSES 100

typedef struct {
    int pid;
    char name[20];
    int status;
} Process;

int main() {
    int numProcesses = 0;
    Process processes[MAX_PROCESSES];

    FILE *fp;
    char line[100];
    char *token;

    fp = fopen("/proc/stat", "r");
    if(fp == NULL) {
        printf("Error opening /proc/stat\n");
        exit(1);
    }

    while(fgets(line, sizeof(line), fp)!= NULL) {
        token = strtok(line, " ");
        if(token!= NULL) {
            if(strcmp(token, "procs_blocked") == 0) {
                numProcesses = atoi(strtok(NULL, " "));
                break;
            }
        }
    }

    fclose(fp);

    fp = fopen("/proc", "r");
    if(fp == NULL) {
        printf("Error opening /proc\n");
        exit(1);
    }

    int i = 0;
    while(fgets(line, sizeof(line), fp)!= NULL) {
        if(line[0] >= '0' && line[0] <= '9') {
            token = strtok(line, " ");
            processes[i].pid = atoi(token);

            token = strtok(NULL, " ");
            strcpy(processes[i].name, token);

            processes[i].status = 1;
            i++;

            if(i >= numProcesses) {
                break;
            }
        }
    }

    fclose(fp);

    printf("Process ID\tProcess Name\tStatus\n");
    for(int j = 0; j < i; j++) {
        printf("%d\t\t%s\t\t%d\n", processes[j].pid, processes[j].name, processes[j].status);
    }

    return 0;
}