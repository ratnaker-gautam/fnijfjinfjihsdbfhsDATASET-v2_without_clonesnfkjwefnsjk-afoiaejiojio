//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#define MAX_PROCESSES 1024
#define MAX_PROCESS_NAME 256

typedef struct {
    int pid;
    char name[MAX_PROCESS_NAME];
} process_t;

int main() {
    int num_processes = 0;
    process_t processes[MAX_PROCESSES];

    // Open the /proc directory
    int proc_dir = open("/proc", O_RDONLY);
    if (proc_dir == -1) {
        printf("Error opening /proc directory.\n");
        exit(1);
    }

    // Iterate through the directory and find process IDs
    char path[MAX_PROCESS_NAME];
    while (num_processes < MAX_PROCESSES) {
        sprintf(path, "/proc/%d", num_processes);
        struct stat stat_buf;
        if (stat(path, &stat_buf) == 0 && S_ISDIR(stat_buf.st_mode)) {
            processes[num_processes].pid = num_processes;
            strcpy(processes[num_processes].name, path);
            num_processes++;
        }
    }

    // Close the /proc directory
    close(proc_dir);

    // Print the list of processes
    printf("Process ID\tProcess Name\n");
    for (int i = 0; i < num_processes; i++) {
        printf("%d\t%s\n", processes[i].pid, processes[i].name);
    }

    return 0;
}