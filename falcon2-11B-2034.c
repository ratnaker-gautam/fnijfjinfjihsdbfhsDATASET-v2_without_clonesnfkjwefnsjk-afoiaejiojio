//Falcon2-11B DATASET v1.0 Category: Smart home automation ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <errno.h>

// Function to read temperature from sensor
int read_temperature() {
    int fd = open("/dev/sensor", O_RDONLY);
    if (fd < 0) {
        perror("Failed to open temperature sensor");
        exit(EXIT_FAILURE);
    }

    int temperature = 0;
    int read_count = 0;
    int bytes_read;
    while ((bytes_read = read(fd, &temperature, sizeof(temperature))) > 0) {
        read_count++;
        if (bytes_read!= sizeof(temperature)) {
            perror("Failed to read temperature sensor");
            exit(EXIT_FAILURE);
        }
    }

    close(fd);
    if (read_count < 1) {
        perror("Failed to read temperature sensor");
        exit(EXIT_FAILURE);
    }

    return temperature;
}

// Function to set light bulb state
void set_light_state(int state) {
    int fd = open("/dev/actuator", O_WRONLY);
    if (fd < 0) {
        perror("Failed to open light actuator");
        exit(EXIT_FAILURE);
    }

    int bytes_written;
    if (state) {
        bytes_written = write(fd, "on", 3);
        if (bytes_written!= 3) {
            perror("Failed to set light on");
            exit(EXIT_FAILURE);
        }
    } else {
        bytes_written = write(fd, "off", 4);
        if (bytes_written!= 4) {
            perror("Failed to set light off");
            exit(EXIT_FAILURE);
        }
    }

    close(fd);
}

int main() {
    int temperature = read_temperature();
    printf("Temperature: %d\n", temperature);
    set_light_state(temperature > 25);
    return 0;
}