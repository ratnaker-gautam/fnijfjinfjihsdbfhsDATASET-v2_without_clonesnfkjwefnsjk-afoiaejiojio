//Falcon-180B DATASET v1.0 Category: Intrusion detection system ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#define BUF_SIZE 1024

void read_file(int fd, char *filename) {
    char buf[BUF_SIZE];
    int bytes_read;

    while ((bytes_read = read(fd, buf, BUF_SIZE)) > 0) {
        buf[bytes_read - 1] = '\0'; // null terminate the buffer
        printf("%s", buf);
    }
}

void monitor_file(char *filename) {
    int fd;
    char buf[BUF_SIZE];
    int bytes_read;

    fd = open(filename, O_RDONLY);
    if (fd == -1) {
        printf("Error: could not open file %s\n", filename);
        exit(1);
    }

    while (1) {
        bytes_read = read(fd, buf, BUF_SIZE);
        if (bytes_read == -1) {
            printf("Error: could not read from file %s\n", filename);
            exit(1);
        }

        if (bytes_read == 0) {
            printf("End of file reached for %s\n", filename);
            break;
        }

        if (buf[0] == 'a') {
            printf("Intrusion detected in file %s\n", filename);
            break;
        }
    }

    close(fd);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s filename\n", argv[0]);
        exit(1);
    }

    char *filename = argv[1];
    monitor_file(filename);

    return 0;
}