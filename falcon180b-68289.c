//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#define MAX_PROCESSES 1024
#define MAX_PROCESS_NAME_LENGTH 16

typedef struct {
    int pid;
    char name[MAX_PROCESS_NAME_LENGTH];
} Process;

int get_processes(Process *processes) {
    char path[64] = "/proc/";
    int count = 0;

    for (int i = 1; i < MAX_PROCESSES; i++) {
        sprintf(path + strlen(path), "%d", i);
        if (access(path, F_OK) == 0) {
            FILE *fp;
            char cmdline[80];

            sprintf(path + strlen(path), "/cmdline");
            fp = fopen(path, "r");
            if (fp!= NULL) {
                fgets(cmdline, sizeof(cmdline), fp);
                fclose(fp);
            } else {
                strcpy(cmdline, "N/A");
            }

            strncpy(processes[count].name, cmdline, MAX_PROCESS_NAME_LENGTH);
            processes[count].pid = i;
            count++;
        }
    }

    return count;
}

int main() {
    Process processes[MAX_PROCESSES];
    int num_processes;

    num_processes = get_processes(processes);

    printf("PID\tName\n");
    for (int i = 0; i < num_processes; i++) {
        printf("%d\t%s\n", processes[i].pid, processes[i].name);
    }

    return 0;
}