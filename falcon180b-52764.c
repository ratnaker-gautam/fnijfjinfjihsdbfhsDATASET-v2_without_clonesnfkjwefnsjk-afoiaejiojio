//Falcon-180B DATASET v1.0 Category: CPU usage monitor ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/time.h>
#include <sys/resource.h>

#define INTERVAL 1 // in seconds

void print_cpu_usage(int cpu_percent)
{
    printf("CPU usage: %d%%\n", cpu_percent);
}

int main()
{
    int fd;
    struct rusage usage;
    int cpu_percent;
    int prev_total_jiffies = 0;

    if ((fd = open("/proc/self/stat", O_RDONLY)) == -1)
    {
        perror("open");
        exit(1);
    }

    while (1)
    {
        if (read(fd, &usage, sizeof(struct rusage)) == -1)
        {
            perror("read");
            exit(1);
        }

        cpu_percent = (int) ((usage.ru_utime.tv_sec - prev_total_jiffies) * 100 / INTERVAL);
        prev_total_jiffies = usage.ru_utime.tv_sec;

        print_cpu_usage(cpu_percent);

        close(fd);
        sleep(INTERVAL);
        if ((fd = open("/proc/self/stat", O_RDONLY)) == -1)
        {
            perror("open");
            exit(1);
        }
    }

    return 0;
}