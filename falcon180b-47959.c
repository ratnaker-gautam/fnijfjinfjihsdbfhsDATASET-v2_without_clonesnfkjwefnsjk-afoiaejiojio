//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PROCESSES 100
#define MAX_PROCESS_NAME_LEN 20

typedef struct {
    int pid;
    char name[MAX_PROCESS_NAME_LEN];
} process;

void add_process(process *list, int size, int pid, char *name) {
    if (size >= MAX_PROCESSES) {
        printf("Error: Process list is full!\n");
        return;
    }

    strncpy(list[size].name, name, MAX_PROCESS_NAME_LEN);
    list[size].pid = pid;

    size++;
}

void print_processes(process *list, int size) {
    printf("Process ID\tProcess Name\n");

    for (int i = 0; i < size; i++) {
        printf("%d\t%s\n", list[i].pid, list[i].name);
    }
}

int main() {
    process process_list[MAX_PROCESSES];
    int process_count = 0;

    FILE *fp;
    char line[100];

    fp = fopen("/proc/self/status", "r");

    if (fp == NULL) {
        printf("Error: Could not open /proc/self/status!\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), fp)!= NULL) {
        if (strncmp(line, "Name:", 5) == 0) {
            char *name = line + 6;

            while (*name!= '\n') {
                name++;
            }

            *name = '\0';

            add_process(process_list, process_count, getpid(), name);
        }
    }

    fclose(fp);

    print_processes(process_list, process_count);

    return 0;
}