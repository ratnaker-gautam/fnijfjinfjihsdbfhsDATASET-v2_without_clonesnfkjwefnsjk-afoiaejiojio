//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>
#include <ctype.h>

#define MAX_PROCESSES 100
#define MAX_LINE_LENGTH 1024

typedef struct {
    int pid;
    char name[MAX_LINE_LENGTH];
    int cpu_usage;
} process_t;

void get_processes(process_t *processes) {
    char proc_file[MAX_LINE_LENGTH];
    FILE *fp;
    char line[MAX_LINE_LENGTH];
    int count = 0;

    sprintf(proc_file, "/proc/self/status");
    fp = fopen(proc_file, "r");

    if (fp!= NULL) {
        while (fgets(line, MAX_LINE_LENGTH, fp)!= NULL) {
            if (count >= MAX_PROCESSES) {
                break;
            }

            if (strstr(line, "Name:")!= NULL) {
                strcpy(processes[count].name, line + 6);
            } else if (strstr(line, "Pid:")!= NULL) {
                processes[count].pid = atoi(line + 5);
            } else if (strstr(line, "CPU:")!= NULL) {
                processes[count].cpu_usage = atoi(line + 5);
            }

            count++;
        }

        fclose(fp);
    }
}

void print_processes(process_t *processes, int count) {
    int i;

    for (i = 0; i < count; i++) {
        printf("%d\t%s\t%d\n", processes[i].pid, processes[i].name, processes[i].cpu_usage);
    }
}

int main() {
    process_t processes[MAX_PROCESSES];
    int count;

    get_processes(processes);
    count = 0;

    while (count < MAX_PROCESSES) {
        usleep(100000);
        get_processes(processes);
        count = 0;

        for (int i = 0; i < MAX_PROCESSES; i++) {
            if (processes[i].pid!= 0) {
                count++;
            }
        }

        if (count > 0) {
            print_processes(processes, count);
        }
    }

    return 0;
}