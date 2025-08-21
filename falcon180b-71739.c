//Falcon-180B DATASET v1.0 Category: CPU usage monitor ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#define MAX_PROCS 1024
#define MAX_LINE 1024

typedef struct {
    int pid;
    char comm[MAX_LINE];
    int cpu_usage;
} proc_info_t;

void get_proc_info(proc_info_t* proc_info, int num_procs) {
    char path[MAX_LINE];
    FILE* fp;
    char line[MAX_LINE];
    int found = 0;

    for (int i = 0; i < num_procs; i++) {
        sprintf(path, "/proc/%d/stat", i);
        fp = fopen(path, "r");
        if (fp == NULL) {
            continue;
        }

        while (fgets(line, MAX_LINE, fp)!= NULL) {
            sscanf(line, "%s %d %d %d %d %d %d %d %d",
                   proc_info[i].comm,
                   &proc_info[i].pid,
                   &proc_info[i].cpu_usage,
                   &proc_info[i].cpu_usage,
                   &proc_info[i].cpu_usage,
                   &proc_info[i].cpu_usage,
                   &proc_info[i].cpu_usage,
                   &proc_info[i].cpu_usage,
                   &proc_info[i].cpu_usage);

            found = 1;
            break;
        }

        fclose(fp);
    }
}

void print_proc_info(proc_info_t* proc_info, int num_procs) {
    for (int i = 0; i < num_procs; i++) {
        if (proc_info[i].pid == 0) {
            continue;
        }

        printf("%s (%d) CPU Usage: %d%%\n", proc_info[i].comm, proc_info[i].pid, proc_info[i].cpu_usage);
    }
}

int main() {
    int num_procs = 0;
    proc_info_t proc_info[MAX_PROCS];

    while (1) {
        get_proc_info(proc_info, num_procs);
        print_proc_info(proc_info, num_procs);
        sleep(5);
    }

    return 0;
}