//GPT-4o-mini DATASET v1.0 Category: Drone Remote Control ; Style: ephemeral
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

void setup_serial(int *fd) {
    struct termios options;
    
    *fd = open(DEVICE, O_RDWR | O_NOCTTY | O_NDELAY);
    if (*fd == -1) {
        perror("Unable to open serial port");
        exit(EXIT_FAILURE);
    }

    fcntl(*fd, F_SETFL, 0);
    tcgetattr(*fd, &options);
    cfsetispeed(&options, BAUDRATE);
    cfsetospeed(&options, BAUDRATE);

    options.c_cflag |= (CLOCAL | CREAD);
    options.c_cflag &= ~PARENB; // No parity
    options.c_cflag &= ~CSTOPB; // 1 stop bit
    options.c_cflag &= ~CSIZE;
    options.c_cflag |= CS8; // 8 data bits
    options.c_iflag &= ~(IXON | IXOFF | IXANY); // No flow control
    options.c_lflag &= ~(ICANON | ECHO | ECHOE | ISIG); // Raw input
    options.c_oflag &= ~OPOST; // Raw output

    tcsetattr(*fd, TCSANOW, &options);
}

void send_command(int fd, const char *command) {
    write(fd, command, strlen(command));
    printf("Sent command: %s\n", command);
}

void receive_response(int fd) {
    char buffer[BUFFER_SIZE];
    int n = read(fd, buffer, sizeof(buffer) - 1);

    if (n < 0) {
        perror("Error reading from serial port");
    } else {
        buffer[n] = '\0';
        printf("Received response: %s\n", buffer);
    }
}

void display_menu() {
    printf("\n--- Drone Remote Control ---\n");
    printf("1. Take Off\n");
    printf("2. Land\n");
    printf("3. Move Forward\n");
    printf("4. Move Backward\n");
    printf("5. Turn Left\n");
    printf("6. Turn Right\n");
    printf("7. Exit\n");
    printf("---------------------------\n");
    printf("Select an option: ");
}

int main(void) {
    int fd;
    setup_serial(&fd);
    
    char option;
    while (1) {
        display_menu();
        option = getchar(); // get the option from user
        getchar(); // to consume the newline character
        
        switch (option) {
            case '1':
                send_command(fd, "TAKE_OFF\n");
                receive_response(fd);
                break;
            case '2':
                send_command(fd, "LAND\n");
                receive_response(fd);
                break;
            case '3':
                send_command(fd, "MOVE_FORWARD\n");
                receive_response(fd);
                break;
            case '4':
                send_command(fd, "MOVE_BACKWARD\n");
                receive_response(fd);
                break;
            case '5':
                send_command(fd, "TURN_LEFT\n");
                receive_response(fd);
                break;
            case '6':
                send_command(fd, "TURN_RIGHT\n");
                receive_response(fd);
                break;
            case '7':
                send_command(fd, "EXIT\n");
                receive_response(fd);
                close(fd);
                printf("Exiting...\n");
                return 0;
            default:
                printf("Invalid option. Please select again.\n");
                break;
        }
    }

    close(fd);
    return 0;
}