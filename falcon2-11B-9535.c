//Falcon2-11B DATASET v1.0 Category: Temperature monitor ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <string.h>
#include <errno.h>

#define BUFF_SIZE 512

int main() {
    char buffer[BUFF_SIZE];
    int fd;
    char *sensor;
    struct stat st;
    ssize_t bytes_read;

    if (access("sensors", X_OK)!= 0) {
        printf("sensors command not found, sorry\n");
        return 1;
    }

    fd = open("/dev/sensors", O_RDONLY);
    if (fd == -1) {
        printf("Unable to open /dev/sensors, sorry\n");
        return 1;
    }

    fstat(fd, &st);
    if (fstat(fd, &st) == -1) {
        printf("Unable to get file status, sorry\n");
        return 1;
    }

    bytes_read = read(fd, buffer, BUFF_SIZE);
    if (bytes_read == -1) {
        printf("Unable to read from /dev/sensors, sorry\n");
        return 1;
    }

    buffer[bytes_read] = '\0';

    printf("Temperature: %s\n", buffer);

    sensor = strstr(buffer, "Temperature");
    if (sensor!= NULL) {
        *sensor = '\0';
        printf("Temperature: %s\n", sensor);
    }

    while (1) {
        sleep(2);
        bytes_read = read(fd, buffer, BUFF_SIZE);
        if (bytes_read == -1) {
            printf("Unable to read from /dev/sensors, sorry\n");
            return 1;
        }

        buffer[bytes_read] = '\0';

        printf("Temperature: %s\n", buffer);
    }

    close(fd);
    return 0;
}