//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#define MAX_PROCESSES 100
#define MAX_LINE_LENGTH 1024

typedef struct {
    int pid;
    char name[MAX_LINE_LENGTH];
} process_t;

void print_processes(process_t *processes, int num_processes) {
    for (int i = 0; i < num_processes; i++) {
        printf("%d: %s\n", processes[i].pid, processes[i].name);
    }
}

int main() {
    process_t processes[MAX_PROCESSES];
    int num_processes = 0;
    FILE *fp;
    char line[MAX_LINE_LENGTH];
    char *ptr;

    if ((fp = fopen("/proc/self/status", "r")) == NULL) {
        printf("Error: Failed to open /proc/self/status\n");
        return 1;
    }

    while (fgets(line, MAX_LINE_LENGTH, fp)!= NULL) {
        if (strncmp(line, "Name:", 5) == 0) {
            strcpy(processes[num_processes].name, line + 6);
            num_processes++;
        }
    }

    fclose(fp);

    if (num_processes == 0) {
        printf("Error: Failed to get process name\n");
        return 1;
    }

    printf("Processes:\n");
    print_processes(processes, num_processes);

    return 0;
}