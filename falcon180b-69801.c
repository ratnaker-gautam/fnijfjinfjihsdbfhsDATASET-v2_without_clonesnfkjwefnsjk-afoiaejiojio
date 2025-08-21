//Falcon-180B DATASET v1.0 Category: CPU usage monitor ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <string.h>
#include <sys/time.h>
#include <sys/resource.h>

#define CPUS 3
#define INTERVAL 1

struct rusage usage;

void print_cpu_usage(int i) {
    double cpu_percent = 0.0;
    int sys_time = usage.ru_stime.tv_sec * 1000 + usage.ru_stime.tv_usec / 1000;
    int user_time = usage.ru_utime.tv_sec * 1000 + usage.ru_utime.tv_usec / 1000;
    cpu_percent = ((double) (user_time + sys_time) / (double) (sys_time + user_time + 1)) * 100;
    printf("CPU %d usage: %.2f%%\n", i, cpu_percent);
}

int main() {
    int i;
    int fd[CPUS];
    char *filename[CPUS] = {"/proc/self/stat"}; //for self process monitoring
    char buf[1024];
    for (i = 0; i < CPUS; i++) {
        fd[i] = open(filename[i], O_RDONLY);
        if (fd[i] == -1) {
            printf("Failed to open %s\n", filename[i]);
            return 1;
        }
    }
    while (1) {
        for (i = 0; i < CPUS; i++) {
            memset(&usage, 0, sizeof(struct rusage));
            read(fd[i], buf, sizeof(buf));
            sscanf(buf, "%*s %*s %*s %*s %*s %*s %lu %lu", &usage.ru_utime.tv_sec, &usage.ru_utime.tv_usec);
            sscanf(buf, "%*s %*s %*s %*s %*s %*s %lu %lu", &usage.ru_stime.tv_sec, &usage.ru_stime.tv_usec);
            close(fd[i]);
            fd[i] = open(filename[i], O_RDONLY);
        }
        for (i = 0; i < CPUS; i++) {
            print_cpu_usage(i);
        }
        sleep(INTERVAL);
    }
    return 0;
}