//Falcon2-11B DATASET v1.0 Category: CPU usage monitor ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <string.h>
#include <errno.h>

#define MAX_LINE 1000
#define MAX_SIZE 1024

typedef struct
{
    char filename[MAX_SIZE];
    int fd;
} Monitor;

void read_cpu_usage(Monitor *m)
{
    char line[MAX_LINE];
    int bytes_read;

    bytes_read = read(m->fd, line, MAX_LINE);
    if (bytes_read < 0)
    {
        perror("read error");
        exit(1);
    }
    else if (bytes_read == 0)
    {
        perror("file closed");
        exit(1);
    }
    printf("%s\n", line);
}

void monitor_cpu_usage(Monitor *m)
{
    read_cpu_usage(m);
    usleep(1000000);
    read_cpu_usage(m);
}

int main(int argc, char *argv[])
{
    Monitor monitor;

    if (argc!= 2)
    {
        fprintf(stderr, "Usage: %s <file>\n", argv[0]);
        exit(1);
    }

    if ((monitor.fd = open(argv[1], O_RDONLY)) == -1)
    {
        perror("open");
        exit(1);
    }

    monitor_cpu_usage(&monitor);

    return 0;
}