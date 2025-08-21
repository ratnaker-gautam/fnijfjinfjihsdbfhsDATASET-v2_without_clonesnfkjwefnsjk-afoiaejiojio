//Falcon-180B DATASET v1.0 Category: RAM usage monitor ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/statvfs.h>

#define BUF_SIZE 1024

typedef struct {
    int pid;
    char name[20];
    int ram_usage;
} Process;

void read_proc_stat(char *buf) {
    FILE *fp = fopen("/proc/stat", "r");
    if (fp == NULL) {
        printf("Error reading /proc/stat\n");
        exit(1);
    }

    fgets(buf, BUF_SIZE, fp);
    fclose(fp);
}

int get_ram_usage(char *buf) {
    int ram_usage = 0;
    char *ptr = strstr(buf, "rss");
    if (ptr!= NULL) {
        ptr += 4;
        while (*ptr >= '0' && *ptr <= '9') {
            ram_usage = ram_usage * 10 + (*ptr - '0');
            ptr++;
        }
    }

    return ram_usage;
}

int get_process_info(int pid, char name[20], int *ram_usage) {
    char path[20];
    sprintf(path, "/proc/%d", pid);

    char buf[BUF_SIZE];
    read_proc_stat(buf);

    int proc_ram_usage = get_ram_usage(buf);
    *ram_usage = proc_ram_usage;

    FILE *fp = fopen(path, "r");
    if (fp == NULL) {
        printf("Error reading /proc/%d\n", pid);
        exit(1);
    }

    fgets(name, 20, fp);
    fclose(fp);

    return 0;
}

void print_processes(Process *procs, int num_procs) {
    printf("PID\tName\tRAM Usage\n");
    for (int i = 0; i < num_procs; i++) {
        printf("%d\t%s\t%d KB\n", procs[i].pid, procs[i].name, procs[i].ram_usage / 1024);
    }
}

int main(int argc, char **argv) {
    int num_procs = 10;
    Process procs[num_procs];

    for (int i = 0; i < num_procs; i++) {
        int pid = i + 1;
        char name[20];
        int ram_usage;

        get_process_info(pid, name, &ram_usage);

        strcpy(procs[i].name, name);
        procs[i].pid = pid;
        procs[i].ram_usage = ram_usage;
    }

    print_processes(procs, num_procs);

    return 0;
}