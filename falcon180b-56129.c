//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <string.h>

#define MAX_PROCESSES 1024
#define MAX_PROCESS_NAME_LENGTH 16

typedef struct {
    int pid;
    char name[MAX_PROCESS_NAME_LENGTH];
} process_t;

int main() {
    process_t processes[MAX_PROCESSES];
    int num_processes = 0;

    FILE *proc_file = fopen("/proc/self/status", "r");
    if (proc_file == NULL) {
        printf("Error: could not open /proc/self/status\n");
        exit(1);
    }

    char line[1024];
    while (fgets(line, sizeof(line), proc_file)!= NULL) {
        if (strstr(line, "Name:")!= NULL) {
            char *name_start = strchr(line, ':') + 1;
            strncpy(processes[num_processes].name, name_start, MAX_PROCESS_NAME_LENGTH - 1);
            processes[num_processes].name[MAX_PROCESS_NAME_LENGTH - 1] = '\0';
            processes[num_processes].pid = getpid();
            num_processes++;
        }
    }

    fclose(proc_file);

    if (num_processes == 0) {
        printf("No processes found\n");
        exit(1);
    }

    printf("Processes:\n");
    for (int i = 0; i < num_processes; i++) {
        printf("%d: %s\n", processes[i].pid, processes[i].name);
    }

    return 0;
}