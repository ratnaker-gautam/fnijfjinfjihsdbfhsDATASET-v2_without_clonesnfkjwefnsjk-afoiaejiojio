//Falcon-180B DATASET v1.0 Category: CPU usage monitor ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <sys/sysinfo.h>

#define BUFFER_SIZE 1024

typedef struct {
    char *name;
    int priority;
} Process;

int compare_processes(const void *a, const void *b) {
    return (*(Process *)b).priority - (*(Process *)a).priority;
}

void get_processes(Process *processes, int *num_processes) {
    FILE *file;
    char line[BUFFER_SIZE];
    int count = 0;

    file = fopen("/proc/self/status", "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    while (fgets(line, BUFFER_SIZE, file)!= NULL) {
        if (strncmp(line, "Name:", 5) == 0) {
            processes[count].name = strdup(line + 6);
        } else if (strncmp(line, "Priority:", 9) == 0) {
            processes[count].priority = atoi(line + 9);
        }
    }

    fclose(file);
    *num_processes = count;
}

int main() {
    Process processes[100];
    int num_processes;

    get_processes(processes, &num_processes);

    qsort(processes, num_processes, sizeof(Process), compare_processes);

    for (int i = 0; i < num_processes; i++) {
        printf("%s (Priority: %d)\n", processes[i].name, processes[i].priority);
    }

    return 0;
}