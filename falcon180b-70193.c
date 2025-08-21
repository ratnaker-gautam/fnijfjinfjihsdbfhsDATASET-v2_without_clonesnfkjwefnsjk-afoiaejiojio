//Falcon-180B DATASET v1.0 Category: Drone Remote Control ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <termios.h>
#include <sys/ioctl.h>

#define BAUDRATE B9600
#define MODEMDEVICE "/dev/ttyUSB0"

void send_command(int fd, char* command) {
    write(fd, command, strlen(command));
    usleep(100000); // Wait for 100ms before sending next command
}

int main() {
    int fd;
    struct termios options;

    // Open the modem device
    fd = open(MODEMDEVICE, O_RDWR);
    if (fd < 0) {
        printf("Error: Could not open device %s\n", MODEMDEVICE);
        exit(1);
    }

    // Get the current options for the device
    tcgetattr(fd, &options);

    // Set the baudrate
    cfsetispeed(&options, BAUDRATE);
    cfsetospeed(&options, BAUDRATE);

    // Set the options for the device
    tcsetattr(fd, TCSANOW, &options);

    // Takeoff
    send_command(fd, "AT*REF=1,1\r");

    // Fly forward
    send_command(fd, "AT*PC=1,0,0,0,0\r");

    // Turn left
    send_command(fd, "AT*PC=1,0,0,0,1\r");

    // Turn right
    send_command(fd, "AT*PC=1,0,0,1,0\r");

    // Fly backward
    send_command(fd, "AT*PC=1,0,0,1,1\r");

    // Land
    send_command(fd, "AT*REF=0,1\r");

    // Close the device
    close(fd);

    return 0;
}