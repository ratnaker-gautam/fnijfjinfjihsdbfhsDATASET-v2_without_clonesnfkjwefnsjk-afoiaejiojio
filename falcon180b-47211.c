//Falcon-180B DATASET v1.0 Category: RAM usage monitor ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/statvfs.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/time.h>
#include <time.h>

#define MAX_PROCESSES 1024

typedef struct process_info {
    pid_t pid;
    char name[16];
    int memory;
} ProcessInfo;

int get_processes(ProcessInfo* processes, int count) {
    FILE* file = fopen("/proc/self/status", "r");
    if (file == NULL) {
        return -1;
    }

    char line[256];
    int i = 0;
    while (fgets(line, sizeof(line), file)!= NULL) {
        if (i >= count) {
            break;
        }

        char* token = strtok(line, ":");
        if (token == NULL) {
            continue;
        }

        if (strcmp(token, "VmSize") == 0) {
            processes[i].pid = getpid();
            strncpy(processes[i].name, "self", 16);
            processes[i].memory = atoi(strtok(NULL, ":"));
            i++;
        }
    }

    fclose(file);
    return i;
}

int main() {
    ProcessInfo processes[MAX_PROCESSES];
    int count = get_processes(processes, MAX_PROCESSES);

    printf("PID\tName\tMemory\n");
    for (int i = 0; i < count; i++) {
        printf("%d\t%s\t%d\n", processes[i].pid, processes[i].name, processes[i].memory);
    }

    return 0;
}