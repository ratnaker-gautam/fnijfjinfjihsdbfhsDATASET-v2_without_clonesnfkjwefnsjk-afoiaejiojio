//Falcon-180B DATASET v1.0 Category: CPU usage monitor ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/time.h>

#define BUF_SIZE 1024
#define PROC_FILE "/proc/stat"
#define CPU_USAGE_LINE "cpu "

int main() {
    int fd, ret;
    char buf[BUF_SIZE];
    struct stat stat_buf;
    float cpu_usage;

    // Open /proc/stat file
    fd = open(PROC_FILE, O_RDONLY);
    if (fd == -1) {
        printf("Can't open /proc/stat file\n");
        exit(1);
    }

    // Get file status
    ret = fstat(fd, &stat_buf);
    if (ret == -1) {
        printf("Can't get file status\n");
        close(fd);
        exit(1);
    }

    // Read file content
    ret = read(fd, buf, BUF_SIZE);
    if (ret == -1) {
        printf("Can't read file content\n");
        close(fd);
        exit(1);
    }

    // Find CPU usage line
    char *cpu_line = strstr(buf, CPU_USAGE_LINE);
    if (cpu_line == NULL) {
        printf("Can't find CPU usage line\n");
        close(fd);
        exit(1);
    }

    // Extract CPU usage value
    char *token = strtok(cpu_line, " ");
    cpu_usage = atof(token);

    printf("CPU usage: %.2f%%\n", cpu_usage);

    close(fd);
    return 0;
}