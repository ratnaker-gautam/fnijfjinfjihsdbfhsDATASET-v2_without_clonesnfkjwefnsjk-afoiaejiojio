//Falcon-180B DATASET v1.0 Category: CPU usage monitor ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/statvfs.h>
#include <sys/time.h>
#include <unistd.h>
#include <fcntl.h>

#define BUF_SIZE 1024

int main() {
    char *filename = "/proc/stat";
    int fd = open(filename, O_RDONLY);
    if (fd == -1) {
        printf("Error opening %s\n", filename);
        exit(1);
    }

    char buf[BUF_SIZE];
    int n = read(fd, buf, BUF_SIZE);
    if (n == -1) {
        printf("Error reading %s\n", filename);
        close(fd);
        exit(1);
    }

    char *line = buf;
    while ((line = strchr(line, '\n'))) {
        *line = '\0';
        if (strstr(buf, "cpu")) {
            printf("CPU Usage:\n");
            char *ptr = strtok(buf, " ");
            int user = atoi(ptr);
            ptr = strtok(NULL, " ");
            int nice = atoi(ptr);
            ptr = strtok(NULL, " ");
            int system = atoi(ptr);
            ptr = strtok(NULL, " ");
            int idle = atoi(ptr);
            int total = user + nice + system + idle;
            printf("User: %d%%\n", user * 100 / total);
            printf("Nice: %d%%\n", nice * 100 / total);
            printf("System: %d%%\n", system * 100 / total);
            printf("Idle: %d%%\n", idle * 100 / total);
        }
        line++;
    }

    close(fd);
    return 0;
}