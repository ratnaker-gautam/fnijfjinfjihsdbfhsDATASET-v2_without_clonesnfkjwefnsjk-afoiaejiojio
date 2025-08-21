//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <string.h>

#define MAX_PROCESSES 1024
#define BUF_SIZE 1024

typedef struct {
    int pid;
    char name[16];
    int status;
} process_t;

int main() {
    int count = 0;
    process_t processes[MAX_PROCESSES];

    // Open /proc directory
    int dirfd = open("/proc", O_RDONLY);

    if (dirfd == -1) {
        printf("Error: Failed to open /proc directory.\n");
        exit(1);
    }

    // Iterate through all processes
    for (int i = 0; i < MAX_PROCESSES; i++) {
        char path[BUF_SIZE];
        snprintf(path, BUF_SIZE, "/proc/%d", i);

        // Check if process exists
        if (access(path, F_OK)!= -1) {
            FILE *fp;
            char cmdline[BUF_SIZE];

            snprintf(path, BUF_SIZE, "/proc/%d/cmdline", i);

            // Read process command line
            fp = fopen(path, "r");
            if (fp!= NULL) {
                fgets(cmdline, BUF_SIZE, fp);
                fclose(fp);
            } else {
                strcpy(cmdline, "Unknown");
            }

            processes[count].pid = i;
            processes[count].status = 1;
            strncpy(processes[count].name, cmdline, 15);

            count++;
        }
    }

    // Display process information
    printf("PID\tName\tStatus\n");
    for (int i = 0; i < count; i++) {
        printf("%d\t%s\t%d\n", processes[i].pid, processes[i].name, processes[i].status);
    }

    close(dirfd);
    return 0;
}