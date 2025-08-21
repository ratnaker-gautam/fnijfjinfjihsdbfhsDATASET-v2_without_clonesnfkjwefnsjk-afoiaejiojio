//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#define MAX_PROCESSES 100
#define MAX_COMMAND_LENGTH 80

struct process {
    int pid;
    char command[MAX_COMMAND_LENGTH];
};

void print_processes(struct process *processes, int count) {
    printf("Processes running in the kingdom:\n");
    for (int i = 0; i < count; i++) {
        printf("PID: %d\tCommand: %s\n", processes[i].pid, processes[i].command);
    }
}

int main() {
    char filename[80] = "/proc/self/status";
    FILE *file;
    char line[256];
    int count = 0;
    struct process processes[MAX_PROCESSES];

    file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), file)!= NULL) {
        if (strstr(line, "Name")!= NULL) {
            strcpy(processes[count].command, line);
            processes[count].pid = getpid();
            count++;
        }
    }

    if (count == 0) {
        printf("No processes found.\n");
    } else {
        print_processes(processes, count);
    }

    fclose(file);
    return 0;
}