//Falcon-180B DATASET v1.0 Category: GPS Navigation Simulation ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <termios.h>
#include <string.h>
#include <errno.h>
#include <math.h>
#include <time.h>

#define BUFFER_SIZE 80

struct GPSPoint {
    double latitude;
    double longitude;
    time_t time;
};

void readGPS(int fd, struct GPSPoint* gps) {
    char buffer[BUFFER_SIZE];
    int bytes_read;

    bytes_read = read(fd, buffer, BUFFER_SIZE);
    if (bytes_read <= 0) {
        printf("Error reading from GPS device\n");
        return;
    }

    sscanf(buffer, "$GPGGA,%lf,%lf,%d,%d,%d,%d,%d,%lf,%lf,%lf,%s*",
           &gps->latitude, &gps->longitude, &gps->time);
}

void printGPS(struct GPSPoint* gps) {
    printf("Latitude: %lf\n", gps->latitude);
    printf("Longitude: %lf\n", gps->longitude);
    printf("Time: %s\n", ctime(&gps->time));
}

int main() {
    int gps_fd;
    struct GPSPoint gps;

    gps_fd = open("/dev/ttyUSB0", O_RDONLY);
    if (gps_fd == -1) {
        printf("Error opening GPS device\n");
        return 1;
    }

    while (1) {
        readGPS(gps_fd, &gps);
        printGPS(&gps);
        sleep(1);
    }

    close(gps_fd);
    return 0;
}