//GEMINI-pro DATASET v1.0 Category: Temperature monitor ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>

int read_temp(int fd) {
    char buf[128];
    int ret;

    ret = read(fd, buf, sizeof(buf));
    if (ret < 0) {
        perror("read");
        return -1;
    }

    if (ret == 0) {
        return -1;
    }

    int temp = atoi(buf);
    if (temp < -128 || temp > 127) {
        fprintf(stderr, "Invalid temperature: %d\n", temp);
        return -1;
    }

    return temp;
}

void monitor_temp(int fd) {
    int temp = read_temp(fd);
    if (temp < 0) {
        perror("read_temp");
        return;
    }

    printf("Temperature: %d\n", temp);

    sleep(1);

    monitor_temp(fd);
}

int main(int argc, char **argv) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <temperature_file>\n", argv[0]);
        return -1;
    }

    int fd = open(argv[1], O_RDONLY);
    if (fd < 0) {
        perror("open");
        return -1;
    }

    monitor_temp(fd);

    close(fd);

    return 0;
}