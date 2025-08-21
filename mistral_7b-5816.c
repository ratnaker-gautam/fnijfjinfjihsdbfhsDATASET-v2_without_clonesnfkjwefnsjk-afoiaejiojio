//MISTRAL-7B DATASET v1.0 Category: CPU usage monitor ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <sys/sysinfo.h>
#include <time.h>

#define CPU_FILE "/proc/stat"
#define BUF_SIZE 128

typedef struct {
    char id[4];
    long long total;
    long long idle;
    long long nice;
    long long system;
    long long user;
    long long iowait;
    long long irq;
    long long soft_irq;
    long long steal;
    long long guest;
    long long guest_nice;
} cpu_info_t;

cpu_info_t prev_cpu_info, current_cpu_info;
double cpu_usage;

void get_cpu_info(cpu_info_t *cpu_info) {
    int fd = open(CPU_FILE, O_RDONLY);
    char buf[BUF_SIZE];
    char *token;

    if (fd < 0) {
        fprintf(stderr, "Error opening file %s\n", CPU_FILE);
        exit(EXIT_FAILURE);
    }

    read(fd, buf, BUF_SIZE);
    close(fd);

    strcpy(cpu_info->id, buf);

    token = strtok(buf, " ");
    token = strtok(NULL, " ");
    sscanf(token, "%lld%lld%lld%lld%lld%lld%lld%lld%lld%lld%lld%lld%lld%lld%lld",
           &cpu_info->total, &cpu_info->idle, &cpu_info->nice,
           &cpu_info->system, &cpu_info->user, &cpu_info->iowait,
           &cpu_info->irq, &cpu_info->soft_irq, &cpu_info->steal,
           &cpu_info->guest, &cpu_info->guest_nice);
}

int main(void) {
    int interval = 1000; // milliseconds

    while (1) {
        get_cpu_info(&current_cpu_info);

        cpu_usage = 100.0 - (current_cpu_info.idle * 100.0 / current_cpu_info.total);

        printf("CPU usage: %.2f%%\n", cpu_usage);

        get_cpu_info(&prev_cpu_info);

        sleep(interval / 1000.0);
    }

    return 0;
}