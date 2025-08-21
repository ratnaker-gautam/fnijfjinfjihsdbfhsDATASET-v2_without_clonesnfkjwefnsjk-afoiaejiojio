//GPT-4o-mini DATASET v1.0 Category: Drone Remote Control ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <termios.h>
#include <fcntl.h>

#ifdef __linux__
#include <linux/serial.h>
#include <sys/ioctl.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#endif

// Function to set terminal attributes for non-blocking read
void set_terminal_attribute() {
    struct termios newt;
    tcgetattr(STDIN_FILENO, &newt); 
    newt.c_lflag &= ~(ICANON | ECHO); 
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
}

// Function to reset terminal attributes
void reset_terminal_attribute(struct termios *oldt) {
    tcsetattr(STDIN_FILENO, TCSANOW, oldt);
}

// Function to read a character from the terminal
char getch() {
    char c;
    struct termios oldt;
    tcgetattr(STDIN_FILENO, &oldt);
    set_terminal_attribute();
    c = getchar();
    reset_terminal_attribute(&oldt);
    return c;
}

// Function to send command to drone over serial
int send_command(int fd, const char* command) {
    int bytes_written = write(fd, command, strlen(command));
    if (bytes_written < 0) {
        perror("Failed to send command");
        return -1;
    }
    return bytes_written;
}

// Function to connect to the drone via serial
int connect_to_drone(const char* device, int baudrate) {
    int fd = open(device, O_RDWR | O_NOCTTY | O_NDELAY);
    if (fd == -1) {
        perror("Unable to open serial port");
        return -1;
    }

    struct termios options;
    tcgetattr(fd, &options);
    cfsetispeed(&options, baudrate);
    cfsetospeed(&options, baudrate);
    options.c_cflag |= (CLOCAL | CREAD);
    options.c_cflag &= ~PARENB; // No parity
    options.c_cflag &= ~CSTOPB; // 1 stop bit
    options.c_cflag &= ~CSIZE;
    options.c_cflag |= CS8; // 8 data bits
    tcsetattr(fd, TCSANOW, &options);

    return fd;
}

int main() {
    const char* device = "/dev/ttyUSB0";  // Adjust this for your device
    int baudrate = B9600; // Common baudrate for many drones
    int drone_fd = connect_to_drone(device, baudrate);
    if (drone_fd == -1) {
        return EXIT_FAILURE;
    }

    printf("Drone control program. Use the following keys:\n");
    printf("  'w' - Move Up\n");
    printf("  's' - Move Down\n");
    printf("  'a' - Move Left\n");
    printf("  'd' - Move Right\n");
    printf("  'q' - Turn Left\n");
    printf("  'e' - Turn Right\n");
    printf("  'x' - Land\n");
    printf("  'z' - Take Off\n");
    printf("  'k' - Stop\n");
    printf("  'ESC' - Exit program\n");

    char command[50];
    while (1) {
        char ch = getch();
        if (ch == 27) { // Escape key ASCII
            break;
        }

        switch (ch) {
            case 'w':
                strcpy(command, "UP\n");
                break;
            case 's':
                strcpy(command, "DOWN\n");
                break;
            case 'a':
                strcpy(command, "LEFT\n");
                break;
            case 'd':
                strcpy(command, "RIGHT\n");
                break;
            case 'q':
                strcpy(command, "TURN_LEFT\n");
                break;
            case 'e':
                strcpy(command, "TURN_RIGHT\n");
                break;
            case 'x':
                strcpy(command, "LAND\n");
                break;
            case 'z':
                strcpy(command, "TAKEOFF\n");
                break;
            case 'k':
                strcpy(command, "STOP\n");
                break;
            default:
                printf("Invalid command\n");
                continue;
        }

        if (send_command(drone_fd, command) == -1) {
            break;
        }
        printf("Sent command: %s", command);
    }

    close(drone_fd);
    printf("Disconnected from drone. Exiting program.\n");
    return EXIT_SUCCESS;
}