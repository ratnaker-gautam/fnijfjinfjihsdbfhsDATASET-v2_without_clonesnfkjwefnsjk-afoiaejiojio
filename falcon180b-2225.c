//Falcon-180B DATASET v1.0 Category: Drone Remote Control ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <termios.h>
#include <sys/ioctl.h>

#define BAUDRATE B9600
#define DEVICE "/dev/ttyS0"

/* Function prototypes */
void init_serial(int fd);
int send_cmd(int fd, char *cmd);
int read_response(int fd, char *response);

int main() {
    int fd;
    char response[100];

    /* Open serial port */
    fd = open(DEVICE, O_RDWR | O_NOCTTY | O_NDELAY);
    if (fd == -1) {
        printf("Error opening %s\n", DEVICE);
        exit(1);
    }

    /* Set serial port parameters */
    init_serial(fd);

    /* Send takeoff command */
    send_cmd(fd, "TAKEOFF\r");

    /* Read response */
    read_response(fd, response);
    printf("Response: %s\n", response);

    /* Send land command */
    send_cmd(fd, "LAND\r");

    /* Read response */
    read_response(fd, response);
    printf("Response: %s\n", response);

    /* Close serial port */
    close(fd);

    return 0;
}

void init_serial(int fd) {
    struct termios options;

    /* Get current serial port options */
    tcgetattr(fd, &options);

    /* Set baud rate */
    cfsetispeed(&options, BAUDRATE);
    cfsetospeed(&options, BAUDRATE);

    /* Set 8N1 format */
    options.c_cflag = CS8 | CREAD | CLOCAL;
    options.c_iflag = IGNPAR;
    options.c_oflag = 0;
    options.c_lflag = 0;

    /* Set new serial port options */
    tcsetattr(fd, TCSANOW, &options);
}

int send_cmd(int fd, char *cmd) {
    int n;

    /* Send command */
    n = write(fd, cmd, strlen(cmd));
    if (n!= strlen(cmd)) {
        printf("Error writing to %s\n", DEVICE);
        exit(1);
    }

    return 0;
}

int read_response(int fd, char *response) {
    int n;

    /* Read response */
    n = read(fd, response, sizeof(response));
    if (n <= 0) {
        printf("Error reading from %s\n", DEVICE);
        exit(1);
    }

    /* Remove newline character from response */
    response[n - 1] = '\0';

    return 0;
}