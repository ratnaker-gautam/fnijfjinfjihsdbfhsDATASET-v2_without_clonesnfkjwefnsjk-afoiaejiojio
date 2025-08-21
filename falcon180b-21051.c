//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <libgen.h>

#define MAX_PROCESSES 100
#define MAX_COMMAND_LENGTH 80

typedef struct process {
    char name[MAX_COMMAND_LENGTH];
    int pid;
} Process;

void print_processes(Process* processes, int num_processes) {
    printf("Processes:\n");
    for (int i = 0; i < num_processes; i++) {
        printf("%s (%d)\n", processes[i].name, processes[i].pid);
    }
}

int compare_processes(const void* a, const void* b) {
    const Process* process_a = (const Process*)a;
    const Process* process_b = (const Process*)b;

    return strcmp(process_a->name, process_b->name);
}

int get_processes(Process* processes) {
    char path[MAX_COMMAND_LENGTH];
    snprintf(path, MAX_COMMAND_LENGTH, "/proc/self/task/%d/comm", getpid());

    FILE* file = fopen(path, "r");
    if (file == NULL) {
        return -1;
    }

    char buffer[MAX_COMMAND_LENGTH];
    if (fgets(buffer, MAX_COMMAND_LENGTH, file) == NULL) {
        fclose(file);
        return -1;
    }

    int num_processes = 1;
    char* token = strtok(buffer, "\n");
    while (token!= NULL) {
        if (num_processes >= MAX_PROCESSES) {
            break;
        }

        strncpy(processes[num_processes].name, token, MAX_COMMAND_LENGTH);
        processes[num_processes].pid = getpid();
        num_processes++;

        token = strtok(NULL, "\n");
    }

    fclose(file);
    return num_processes;
}

int main() {
    Process processes[MAX_PROCESSES];
    int num_processes = get_processes(processes);

    if (num_processes < 0) {
        printf("Error getting processes\n");
        return 1;
    }

    qsort(processes, num_processes, sizeof(Process), compare_processes);
    print_processes(processes, num_processes);

    return 0;
}