//GEMINI-pro DATASET v1.0 Category: CPU usage monitor ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <signal.h>

#define PROCFILE "/proc/stat"
#define LINE_SIZE 1024

int main(int argc, char **argv) {
    int fd, i, j, k;
    char buf[LINE_SIZE];
    unsigned long long total_prev, total_cur;
    unsigned long long idle_prev, idle_cur;
    double percent;

    if ((fd = open(PROCFILE, O_RDONLY)) < 0) {
        perror("Cannot open " PROCFILE);
        exit(1);
    }

    sleep(1);

    if (read(fd, buf, LINE_SIZE) < 0) {
        perror("Cannot read " PROCFILE);
        exit(1);
    }

    close(fd);

    sscanf(buf, "%*s %llu %llu", &idle_prev, &total_prev);

    while(1) {
        if ((fd = open(PROCFILE, O_RDONLY)) < 0) {
            perror("Cannot open " PROCFILE);
            exit(1);
        }

        if (read(fd, buf, LINE_SIZE) < 0) {
            perror("Cannot read " PROCFILE);
            exit(1);
        }

        close(fd);

        sscanf(buf, "%*s %llu %llu", &idle_cur, &total_cur);

        percent = 100.0 * (total_cur - total_prev - (idle_cur - idle_prev)) / (total_cur - total_prev);

        printf("%.2f%%\n", percent);

        total_prev = total_cur;
        idle_prev = idle_cur;

        sleep(1);
    }

    return 0;
}