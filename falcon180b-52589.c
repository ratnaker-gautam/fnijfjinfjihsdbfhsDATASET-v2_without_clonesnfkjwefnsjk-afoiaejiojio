//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#define BUF_SIZE 1024

/* Function to read data from a file descriptor */
int read_from_fd(int fd, char *buf, int count) {
    int bytes_read = 0;
    while (bytes_read < count) {
        int ret = read(fd, buf + bytes_read, count - bytes_read);
        if (ret <= 0) {
            if (ret == -1) {
                perror("read");
            }
            return ret;
        }
        bytes_read += ret;
    }
    return bytes_read;
}

/* Function to write data to a file descriptor */
int write_to_fd(int fd, const char *buf, int count) {
    int bytes_written = 0;
    while (bytes_written < count) {
        int ret = write(fd, buf + bytes_written, count - bytes_written);
        if (ret <= 0) {
            if (ret == -1) {
                perror("write");
            }
            return ret;
        }
        bytes_written += ret;
    }
    return bytes_written;
}

/* Function to display the system process information */
void display_system_processes(int fd) {
    char buf[BUF_SIZE];
    int bytes_read;

    /* Read the system process information from the file descriptor */
    bytes_read = read_from_fd(fd, buf, BUF_SIZE);
    if (bytes_read <= 0) {
        return;
    }

    /* Display the system process information */
    printf("System Process Information:\n");
    printf("----------------------------\n");
    while (bytes_read > 0) {
        printf("%s", buf);
        bytes_read -= strlen(buf);
    }
    printf("\n");
}

int main() {
    int fd;

    /* Open the system process information file */
    fd = open("/proc/sys/kernel/pid_max", O_RDONLY);
    if (fd == -1) {
        perror("open");
        return 1;
    }

    /* Display the system process information */
    display_system_processes(fd);

    /* Close the file descriptor */
    if (close(fd) == -1) {
        perror("close");
        return 1;
    }

    return 0;
}