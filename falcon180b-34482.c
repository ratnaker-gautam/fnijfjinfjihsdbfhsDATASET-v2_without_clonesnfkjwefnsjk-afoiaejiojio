//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <sys/ioctl.h>
#include <errno.h>
#include <termios.h>

#define DEV_TTY "/dev/ttyS0"
#define BAUD_RATE 9600
#define BUFFER_SIZE 1024

// Function to initialize serial port
int init_serial_port(int fd) {
    struct termios options;
    memset(&options, 0, sizeof(options));
    options.c_cflag = BAUD_RATE | CS8 | CLOCAL | CREAD;
    options.c_iflag = IGNPAR;
    options.c_oflag = 0;
    options.c_lflag = 0;
    tcflush(fd, TCIFLUSH);
    tcsetattr(fd, TCSANOW, &options);
    return 0;
}

// Function to read temperature from serial port
int read_temperature(int fd) {
    char buffer[BUFFER_SIZE];
    int bytes_read;
    char temperature_str[10];
    float temperature;

    bytes_read = read(fd, buffer, BUFFER_SIZE);
    if (bytes_read <= 0) {
        perror("Error reading from serial port");
        return -1;
    }

    strcpy(temperature_str, strstr(buffer, "T:"));
    sscanf(temperature_str, "T:%f", &temperature);

    printf("Current temperature: %.2f C\n", temperature);
    return 0;
}

// Main function
int main() {
    int fd;
    fd = open(DEV_TTY, O_RDWR);
    if (fd == -1) {
        perror("Error opening serial port");
        return -1;
    }

    if (init_serial_port(fd)!= 0) {
        return -1;
    }

    while (1) {
        read_temperature(fd);
        sleep(5);
    }

    close(fd);
    return 0;
}