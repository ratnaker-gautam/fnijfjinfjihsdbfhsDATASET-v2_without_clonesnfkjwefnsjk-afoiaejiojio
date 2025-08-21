//Falcon-180B DATASET v1.0 Category: RAM usage monitor ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PROCESSES 100
#define PROCESS_NAME_LENGTH 50

typedef struct {
    int pid;
    char process_name[PROCESS_NAME_LENGTH];
    int memory_usage;
} process_info;

int get_process_info(process_info* process_list, int count) {
    FILE* fp;
    char line[1024];
    char* token;
    int i = 0;

    fp = fopen("/proc/self/status", "r");
    if (fp == NULL) {
        printf("Error opening /proc/self/status\n");
        return -1;
    }

    while (fgets(line, sizeof(line), fp)!= NULL) {
        token = strtok(line, ":");
        if (token == NULL) {
            continue;
        }

        if (strcmp(token, "VmSize") == 0) {
            token = strtok(NULL, " ");
            process_list[i].memory_usage = atoi(token);
        } else if (strcmp(token, "Name") == 0) {
            strncpy(process_list[i].process_name, strtok(NULL, " "), PROCESS_NAME_LENGTH);
        }

        i++;
        if (i >= count) {
            break;
        }
    }

    fclose(fp);
    return i;
}

void sort_processes(process_info* process_list, int count) {
    int i, j;
    for (i = 0; i < count - 1; i++) {
        for (j = i + 1; j < count; j++) {
            if (process_list[j].memory_usage > process_list[i].memory_usage) {
                process_info temp = process_list[i];
                process_list[i] = process_list[j];
                process_list[j] = temp;
            }
        }
    }
}

void print_process_info(process_info* process_list, int count) {
    int i;
    for (i = 0; i < count; i++) {
        printf("%d - %s - %d\n", process_list[i].pid, process_list[i].process_name, process_list[i].memory_usage);
    }
}

int main() {
    process_info process_list[MAX_PROCESSES];
    int count = get_process_info(process_list, MAX_PROCESSES);
    sort_processes(process_list, count);
    print_process_info(process_list, count);

    return 0;
}