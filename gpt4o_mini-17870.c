//GPT-4o-mini DATASET v1.0 Category: Drone Remote Control ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <signal.h>

#define PORT "/dev/ttyUSB0" // Replace with your drone's serial port
#define BAUDRATE B115200

#define COMMAND_TAKEOFF 1
#define COMMAND_LAND 2
#define COMMAND_UP 3
#define COMMAND_DOWN 4
#define COMMAND_LEFT 5
#define COMMAND_RIGHT 6
#define COMMAND_FORWARD 7
#define COMMAND_BACKWARD 8
#define COMMAND_STOP 9

volatile sig_atomic_t stop_running = 0;

void intHandler(int dummy) {
    stop_running = 1;
}

int init_serial() {
    int serial_port = open(PORT, O_RDWR | O_NOCTTY | O_NDELAY);
    if (serial_port == -1) {
        perror("Unable to open serial port");
        exit(EXIT_FAILURE);
    }

    struct termios options;
    tcgetattr(serial_port, &options);
    cfsetispeed(&options, B115200);
    cfsetospeed(&options, B115200);
    options.c_cflag |= (CLOCAL | CREAD);
    options.c_cflag &= ~PARENB;
    options.c_cflag &= ~CSTOPB;
    options.c_cflag &= ~CSIZE;
    options.c_cflag |= CS8;
    options.c_iflag &= ~(IXON | IXOFF | IXANY);
    options.c_lflag &= ~(ICANON | ECHO | ECHOE | ISIG);
    options.c_oflag &= ~OPOST;

    tcsetattr(serial_port, TCSANOW, &options);
    fcntl(serial_port, F_SETFL, 0);

    return serial_port;
}

void send_command(int serial_port, int command) {
    write(serial_port, &command, sizeof(command));
    fflush(stdout);
}

void display_controls() {
    printf("Drone Remote Control\n");
    printf("Press 'W' to move Up\n");
    printf("Press 'S' to move Down\n");
    printf("Press 'A' to move Left\n");
    printf("Press 'D' to move Right\n");
    printf("Press 'I' to move Forward\n");
    printf("Press 'K' to move Backward\n");
    printf("Press 'T' to Takeoff\n");
    printf("Press 'L' to Land\n");
    printf("Press 'X' to Stop\n");
    printf("Press 'Q' to Quit\n");
}

int main() {
    signal(SIGINT, intHandler);

    int serial_port = init_serial();
    char input_char;
    display_controls();

    while (!stop_running) {
        // Use non-blocking read
        if (read(STDIN_FILENO, &input_char, 1) > 0) {
            switch (input_char) {
                case 'W':
                    send_command(serial_port, COMMAND_UP);
                    printf("Moving Up\n");
                    break;
                case 'S':
                    send_command(serial_port, COMMAND_DOWN);
                    printf("Moving Down\n");
                    break;
                case 'A':
                    send_command(serial_port, COMMAND_LEFT);
                    printf("Moving Left\n");
                    break;
                case 'D':
                    send_command(serial_port, COMMAND_RIGHT);
                    printf("Moving Right\n");
                    break;
                case 'I':
                    send_command(serial_port, COMMAND_FORWARD);
                    printf("Moving Forward\n");
                    break;
                case 'K':
                    send_command(serial_port, COMMAND_BACKWARD);
                    printf("Moving Backward\n");
                    break;
                case 'T':
                    send_command(serial_port, COMMAND_TAKEOFF);
                    printf("Taking Off\n");
                    break;
                case 'L':
                    send_command(serial_port, COMMAND_LAND);
                    printf("Landing\n");
                    break;
                case 'X':
                    send_command(serial_port, COMMAND_STOP);
                    printf("Stopping\n");
                    break;
                case 'Q':
                    stop_running = 1;
                    break;
                default:
                    printf("Unknown command\n");
            }
        }
    }

    send_command(serial_port, COMMAND_LAND); // Ensure landing on exit
    close(serial_port);
    printf("Exiting Drone Control\n");
    return 0;
}