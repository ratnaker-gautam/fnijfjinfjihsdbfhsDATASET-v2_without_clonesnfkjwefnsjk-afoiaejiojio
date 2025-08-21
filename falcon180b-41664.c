//Falcon-180B DATASET v1.0 Category: CPU usage monitor ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#define BUF_SIZE 1024

int main()
{
    FILE *fp;
    char buf[BUF_SIZE];
    int fd, count;
    double cpu_usage;

    // Open /proc/stat
    fd = open("/proc/stat", O_RDONLY);
    if (fd == -1)
    {
        printf("Error opening /proc/stat\n");
        exit(1);
    }

    // Read /proc/stat into buffer
    count = read(fd, buf, BUF_SIZE);
    if (count == -1)
    {
        printf("Error reading /proc/stat\n");
        close(fd);
        exit(1);
    }
    close(fd);

    // Parse /proc/stat buffer
    fp = fopen("/proc/stat", "r");
    if (fp == NULL)
    {
        printf("Error opening /proc/stat\n");
        exit(1);
    }
    while (fgets(buf, BUF_SIZE, fp)!= NULL)
    {
        if (strncmp(buf, "cpu ", 4) == 0)
        {
            sscanf(buf, "cpu %*s %lf", &cpu_usage);
            break;
        }
    }
    fclose(fp);

    // Print CPU usage
    printf("CPU Usage: %.2f%%\n", cpu_usage);

    return 0;
}