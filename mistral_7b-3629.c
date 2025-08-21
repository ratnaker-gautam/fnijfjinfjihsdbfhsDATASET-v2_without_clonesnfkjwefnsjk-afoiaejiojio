//MISTRAL-7B DATASET v1.0 Category: Drone Remote Control ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <termios.h>
#include <time.h>
#include <signal.h>
#include <string.h>

#define DRONE_BAUD_RATE B115200

int fd;
struct termios old_settings;
char drone_input[10];

void drone_init() {
    fd = open("/dev/ttyUSB0", O_RDWR | O_NOCTTY | O_NDELAY);
    if (fd < 0) {
        perror("Cannot open the port");
        exit(1);
    }

    tcgetattr(fd, &old_settings);
    cfsetispeed(&old_settings, DRONE_BAUD_RATE);
    cfsetospeed(&old_settings, DRONE_BAUD_RATE);
    old_settings.c_cflag &= ~PARENB;
    old_settings.c_cflag &= ~CSTOPB;
    old_settings.c_cflag &= ~CSIZE;
    old_settings.c_cflag |= CS8;
    old_settings.c_cflag &= ~CRTSCTS;
    old_settings.c_cflag |= CREAD | CLOCAL;
    old_settings.c_iflag &= ~(IXON | IXOFF | IXANY);
    old_settings.c_iflag &= ~(ICANON | ECHO | ECHOE | ISIG);
    old_settings.c_oflag &= ~OPOST;
    old_settings.c_cc[VMIN] = 0;
    old_settings.c_cc[VTIME] = 5;

    tcsetattr(fd, TCSANOW, &old_settings);
}

void drone_stop() {
    close(fd);
}

void drone_control(char command) {
    if (write(fd, &command, 1) < 0) {
        perror("Error sending command to drone");
        exit(1);
    }

    usleep(100000); // Allow some time for the drone to process the command

    read(fd, drone_input, sizeof(drone_input));

    printf("Drone replied: %s\n", drone_input);
}

void drone_takeoff() {
    drone_control('T');
}

void drone_land() {
    drone_control('L');
}

void drone_forward() {
    drone_control('F');
}

void drone_backward() {
    drone_control('B');
}

void drone_left() {
    drone_control('L');
}

void drone_right() {
    drone_control('R');
}

void drone_up() {
    drone_control('U');
}

void drone_down() {
    drone_control('D');
}

void drone_hover() {
    drone_control('H');
}

void drone_shoot() {
    drone_control('S');
}

void signal_handler(int signum) {
    printf("Exiting...\n");
    drone_stop();
    exit(0);
}

int main() {
    signal(SIGINT, signal_handler);
    drone_init();

    printf("Drone initialized.\n");

    // Your drone adventure begins here!

    drone_takeoff();
    drone_forward();
    drone_right();
    drone_up();
    drone_shoot();
    drone_hover();
    drone_land();

    drone_stop();

    return 0;
}