//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/time.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <poll.h>

int main(int argc, char **argv) {
    int fd;
    struct pollfd poll_fd;
    struct timeval timeout;
    int ret;
    char buf[1024];
    char filename[64];
    int i;

    // Open the file
    sprintf(filename, "/sys/class/thermal/thermal_zone0/temp");
    fd = open(filename, O_RDONLY);
    if (fd < 0) {
        printf("Error opening file\n");
        exit(1);
    }

    // Initialize the pollfd structure
    poll_fd.fd = fd;
    poll_fd.events = POLLIN;

    // Initialize the timeout
    timeout.tv_sec = 0;
    timeout.tv_usec = 100000;

    // Start polling for new data
    while (1) {
        // Wait for new data
        ret = poll(&poll_fd, 1, timeout.tv_usec);
        if (ret < 0) {
            printf("Error polling\n");
            exit(1);
        }

        // Read the data
        ret = read(fd, buf, sizeof(buf));
        if (ret < 0) {
            printf("Error reading\n");
            exit(1);
        }

        // Print the data
        printf("Temperature: %s\n", buf);

        // Close the file
        close(fd);

        // Sleep for 1 second
        sleep(1);

        // Open the file again
        fd = open(filename, O_RDONLY);
        if (fd < 0) {
            printf("Error opening file\n");
            exit(1);
        }

        // Initialize the pollfd structure
        poll_fd.fd = fd;
        poll_fd.events = POLLIN;

        // Initialize the timeout
        timeout.tv_sec = 0;
        timeout.tv_usec = 100000;
    }

    return 0;
}