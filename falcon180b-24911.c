//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <sys/wait.h>

#define MAX_PROCESSES 100
#define MAX_NAME_LEN 16
#define MAX_COMMAND_LEN 80

typedef struct {
    int pid;
    char name[MAX_NAME_LEN];
    char command[MAX_COMMAND_LEN];
} process_t;

void print_processes(process_t *processes, int count) {
    printf("PID\tName\tCommand\n");
    for(int i=0; i<count; i++) {
        printf("%d\t%s\t%s\n", processes[i].pid, processes[i].name, processes[i].command);
    }
}

int main() {
    process_t processes[MAX_PROCESSES];
    int count = 0;

    FILE *fp;
    char line[1024];
    char *token;

    fp = fopen("/proc/self/status", "r");
    if(fp == NULL) {
        printf("Error opening file\n");
        exit(1);
    }

    while(fgets(line, sizeof(line), fp)!= NULL) {
        token = strtok(line, " ");
        while(token!= NULL) {
            if(strcmp(token, "Name:") == 0) {
                strcpy(processes[count].name, strtok(NULL, "\n"));
            } else if(strcmp(token, "State:") == 0) {
                strcpy(processes[count].command, strtok(NULL, "\n"));
            }
            token = strtok(NULL, " ");
        }
        count++;
        if(count >= MAX_PROCESSES) {
            break;
        }
    }

    fclose(fp);

    print_processes(processes, count);

    return 0;
}