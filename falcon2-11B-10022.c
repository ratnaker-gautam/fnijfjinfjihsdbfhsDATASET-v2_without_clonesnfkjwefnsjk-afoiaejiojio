//Falcon2-11B DATASET v1.0 Category: Drone Remote Control ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <termios.h>
#include <sys/ioctl.h>
#include <sys/types.h>
#include <string.h>

int main() {
    int drone_fd = open("/dev/ttyUSB0", O_RDWR);
    if (drone_fd < 0) {
        perror("Error opening drone");
        return 1;
    }
    
    struct termios options;
    memset(&options, 0, sizeof(options));
    options.c_cflag |= (CLOCAL | CREAD);
    options.c_cflag &= ~PARENB;
    options.c_cflag &= ~CSTOPB;
    options.c_cflag &= ~CSIZE;
    options.c_cflag |= CS8;
    options.c_iflag = IGNPAR;
    options.c_lflag = 0;
    options.c_oflag = 0;
    tcgetattr(drone_fd, &options);
    options.c_cflag |= (CSIZE | CREAD);
    tcsetattr(drone_fd, TCSANOW, &options);
    
    struct termios drone_options;
    memset(&drone_options, 0, sizeof(drone_options));
    drone_options.c_cflag |= (CLOCAL | CREAD);
    drone_options.c_cflag &= ~PARENB;
    drone_options.c_cflag &= ~CSTOPB;
    drone_options.c_cflag &= ~CSIZE;
    drone_options.c_cflag |= CS8;
    drone_options.c_iflag = IGNPAR;
    drone_options.c_lflag = 0;
    drone_options.c_oflag = 0;
    tcgetattr(drone_fd, &drone_options);
    drone_options.c_cflag |= (CSIZE | CREAD);
    
    char input[100];
    char output[100];
    
    while (1) {
        read(drone_fd, input, sizeof(input));
        if (strncmp(input, "Takeoff", sizeof("Takeoff")) == 0) {
            write(drone_fd, "Takeoff", sizeof("Takeoff"));
        } else if (strncmp(input, "Land", sizeof("Land")) == 0) {
            write(drone_fd, "Land", sizeof("Land"));
        } else if (strncmp(input, "Forward", sizeof("Forward")) == 0) {
            write(drone_fd, "Forward", sizeof("Forward"));
        } else if (strncmp(input, "Backward", sizeof("Backward")) == 0) {
            write(drone_fd, "Backward", sizeof("Backward"));
        } else if (strncmp(input, "Left", sizeof("Left")) == 0) {
            write(drone_fd, "Left", sizeof("Left"));
        } else if (strncmp(input, "Right", sizeof("Right")) == 0) {
            write(drone_fd, "Right", sizeof("Right"));
        } else if (strncmp(input, "Up", sizeof("Up")) == 0) {
            write(drone_fd, "Up", sizeof("Up"));
        } else if (strncmp(input, "Down", sizeof("Down")) == 0) {
            write(drone_fd, "Down", sizeof("Down"));
        }
    }
    
    close(drone_fd);
    return 0;
}