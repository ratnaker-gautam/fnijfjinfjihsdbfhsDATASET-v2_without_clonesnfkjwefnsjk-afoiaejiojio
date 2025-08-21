//GPT-4o-mini DATASET v1.0 Category: Drone Remote Control ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <termios.h>
#include <string.h>
#include <errno.h>

#define BAUDRATE B9600
#define DEVICE "/dev/ttyUSB0"
#define BUFFER_SIZE 256

struct drone_commands {
    char takeoff[10];
    char land[10];
    char rotate_left[10];
    char rotate_right[10];
    char move_forward[10];
    char move_backward[10];
};

void init_command_set(struct drone_commands *commands) {
    strcpy(commands->takeoff, "TAKEOFF");
    strcpy(commands->land, "LAND");
    strcpy(commands->rotate_left, "ROTATE_L");
    strcpy(commands->rotate_right, "ROTATE_R");
    strcpy(commands->move_forward, "MOVE_FWD");
    strcpy(commands->move_backward, "MOVE_BACK");
}

int setup_serial(const char *device, struct termios *options) {
    int fd = open(device, O_RDWR | O_NOCTTY | O_NDELAY);
    if (fd == -1) {
        perror("open_port: Unable to open serial device");
        return -1;
    }

    fcntl(fd, F_SETFL, 0);
    tcgetattr(fd, options);
    cfsetispeed(options, BAUDRATE);
    cfsetospeed(options, BAUDRATE);
    options->c_cflag |= (CLOCAL | CREAD);
    options->c_cflag &= ~PARENB;
    options->c_cflag &= ~CSTOPB;
    options->c_cflag &= ~CSIZE;
    options->c_cflag |= CS8;

    options->c_iflag &= ~(IXON | IXOFF | IXANY);
    options->c_lflag &= ~(ICANON | ECHO | ECHOE | ISIG);
    options->c_oflag &= ~OPOST;

    options->c_cc[VMIN] = 1;
    options->c_cc[VTIME] = 0;

    tcsetattr(fd, TCSANOW, options);
    return fd;
}

void cleanup_serial(int fd) {
    close(fd);
}

int send_command(int fd, char *command) {
    int n = write(fd, command, strlen(command));
    if (n < 0) {
        perror("write failed");
        return -1;
    }
    return n;
}

void display_commands(struct drone_commands *commands) {
    printf("Drone Commands:\n");
    printf("1. Takeoff: %s\n", commands->takeoff);
    printf("2. Land: %s\n", commands->land);
    printf("3. Rotate Left: %s\n", commands->rotate_left);
    printf("4. Rotate Right: %s\n", commands->rotate_right);
    printf("5. Move Forward: %s\n", commands->move_forward);
    printf("6. Move Backward: %s\n", commands->move_backward);
}

int main() {
    struct termios options;
    struct drone_commands commands;

    init_command_set(&commands);
    display_commands(&commands);

    int fd = setup_serial(DEVICE, &options);
    if (fd < 0) {
        return EXIT_FAILURE;
    }

    char input;
    printf("Enter command number (1-6) to send to drone or 'q' to quit:\n");

    while (1) {
        input = getchar();

        if (input == '1') {
            send_command(fd, commands.takeoff);
        } else if (input == '2') {
            send_command(fd, commands.land);
        } else if (input == '3') {
            send_command(fd, commands.rotate_left);
        } else if (input == '4') {
            send_command(fd, commands.rotate_right);
        } else if (input == '5') {
            send_command(fd, commands.move_forward);
        } else if (input == '6') {
            send_command(fd, commands.move_backward);
        } else if (input == 'q') {
            break;
        } else {
            printf("Invalid input!\n");
        }

        // Clear buffer after reading a character
        while ((getchar()) != '\n');
    }

    cleanup_serial(fd);
    return EXIT_SUCCESS;
}