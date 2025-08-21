//Falcon-180B DATASET v1.0 Category: CPU usage monitor ; Style: invasive
#include<stdio.h>
#include<stdlib.h>
#include<sys/types.h>
#include<sys/stat.h>
#include<fcntl.h>
#include<unistd.h>
#include<sys/time.h>
#include<sys/resource.h>

int main()
{
    int fd;
    struct rusage usage;
    struct timeval t;
    int i;
    double cpu_usage;

    fd = open("/proc/self/stat",O_RDONLY);
    if(fd==-1)
    {
        printf("Error opening /proc/self/stat\n");
        exit(1);
    }

    if(fstat(fd,&t)==-1)
    {
        printf("Error getting file status\n");
        exit(1);
    }

    close(fd);

    fd = open("/proc/self/stat",O_RDONLY);
    if(fd==-1)
    {
        printf("Error opening /proc/self/stat\n");
        exit(1);
    }

    if(read(fd,&t,sizeof(struct timeval))!=sizeof(struct timeval))
    {
        printf("Error reading from /proc/self/stat\n");
        exit(1);
    }

    close(fd);

    getrusage(RUSAGE_SELF,&usage);

    cpu_usage = (double)usage.ru_utime.tv_sec+(double)usage.ru_utime.tv_usec/1000000;

    printf("CPU usage: %.2f%%\n",cpu_usage);

    return 0;
}