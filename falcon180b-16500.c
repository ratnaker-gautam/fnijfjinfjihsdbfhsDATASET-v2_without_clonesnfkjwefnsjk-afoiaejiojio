//Falcon-180B DATASET v1.0 Category: CPU usage monitor ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <string.h>
#include <sys/time.h>
#include <time.h>
#include <sys/resource.h>

int main() {
    int fd;
    struct rusage usage;
    char *filename = "/proc/self/stat";
    char buffer[1024];
    char *token;
    int cpu_usage = 0;

    fd = open(filename, O_RDONLY);

    if(fd == -1) {
        printf("Error: Could not open %s\n", filename);
        exit(1);
    }

    if(read(fd, buffer, 1024) == -1) {
        printf("Error: Could not read from %s\n", filename);
        exit(1);
    }

    close(fd);

    token = strtok(buffer, " ");

    while(token!= NULL) {
        if(strcmp(token, "utime") == 0) {
            token = strtok(NULL, " ");
            cpu_usage += atoi(token);
        }
        token = strtok(NULL, " ");
    }

    getrusage(RUSAGE_SELF, &usage);
    cpu_usage = ((double)cpu_usage / usage.ru_utime.tv_sec) * 100;

    printf("CPU usage: %.2f%%\n", cpu_usage);

    return 0;
}