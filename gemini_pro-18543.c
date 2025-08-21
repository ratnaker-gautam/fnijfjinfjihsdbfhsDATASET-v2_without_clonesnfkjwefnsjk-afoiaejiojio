//GEMINI-pro DATASET v1.0 Category: CPU usage monitor ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <sys/time.h>
#include <unistd.h>

#define MAX_PROC_NUM 1024

struct proc_info {
    int pid;
    char name[256];
    long int cpu_time;
    long int mem_size;
};

struct proc_info proc_list[MAX_PROC_NUM];

int compare_proc_info(const void *a, const void *b) {
    return ((struct proc_info *)a)->cpu_time - ((struct proc_info *)b)->cpu_time;
}

int main(int argc, char **argv) {
    FILE *fp;
    char line[1024];
    int proc_num = 0;
    int i;

    fp = fopen("/proc/stat", "r");
    if (fp == NULL) {
        perror("fopen");
        exit(EXIT_FAILURE);
    }

    while (fgets(line, sizeof(line), fp) != NULL) {
        if (sscanf(line, "%d %s %*s %*s %*s %*s %*s %*s %*s %*s %*s %*s %lu %lu",
                    &proc_list[proc_num].pid,
                    proc_list[proc_num].name,
                    &proc_list[proc_num].cpu_time,
                    &proc_list[proc_num].mem_size) == 4) {
            proc_num++;
        }
    }

    fclose(fp);

    qsort(proc_list, proc_num, sizeof(struct proc_info), compare_proc_info);

    printf("PID\tName\t\tCPU Time\tMem Size\n");
    printf("----\t----\t\t--------\t--------\n");
    for (i = proc_num - 1; i >= 0; i--) {
        printf("%d\t%s\t\t%lu\t%lu\n",
                proc_list[i].pid,
                proc_list[i].name,
                proc_list[i].cpu_time,
                proc_list[i].mem_size);
    }

    return EXIT_SUCCESS;
}