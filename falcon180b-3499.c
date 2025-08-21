//Falcon-180B DATASET v1.0 Category: CPU usage monitor ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#define PROC_STAT "/proc/stat"
#define PROC_SELF_STAT "/proc/self/stat"

#define PROC_STAT_SIZE 1024
#define PROC_SELF_STAT_SIZE 1024

typedef struct {
    char proc_stat[PROC_STAT_SIZE];
    char proc_self_stat[PROC_SELF_STAT_SIZE];
} proc_info_t;

int get_proc_info(proc_info_t* proc_info) {
    int fd_stat, fd_self_stat;
    char buf[PROC_STAT_SIZE], buf_self_stat[PROC_SELF_STAT_SIZE];

    fd_stat = open(PROC_STAT, O_RDONLY);
    if (fd_stat == -1) {
        perror("open");
        exit(1);
    }

    if (read(fd_stat, buf, PROC_STAT_SIZE) == -1) {
        perror("read");
        exit(1);
    }

    close(fd_stat);

    fd_self_stat = open(PROC_SELF_STAT, O_RDONLY);
    if (fd_self_stat == -1) {
        perror("open");
        exit(1);
    }

    if (read(fd_self_stat, buf_self_stat, PROC_SELF_STAT_SIZE) == -1) {
        perror("read");
        exit(1);
    }

    close(fd_self_stat);

    strcpy(proc_info->proc_stat, buf);
    strcpy(proc_info->proc_self_stat, buf_self_stat);

    return 0;
}

int get_cpu_usage(proc_info_t* proc_info) {
    int i;
    char* token;
    long long cpu_total, cpu_idle;

    cpu_total = 0;
    cpu_idle = 0;

    for (i = 0; i < 4; i++) {
        token = strtok(proc_info->proc_self_stat, " ");
        if (token!= NULL) {
            cpu_total += strtol(token, NULL, 10);
        }

        token = strtok(NULL, " ");
        if (token!= NULL) {
            cpu_idle += strtol(token, NULL, 10);
        }
    }

    return (cpu_total - cpu_idle) * 100 / cpu_total;
}

int main() {
    proc_info_t proc_info;
    int cpu_usage;

    get_proc_info(&proc_info);

    cpu_usage = get_cpu_usage(&proc_info);

    printf("Current CPU usage: %d%%\n", cpu_usage);

    return 0;
}