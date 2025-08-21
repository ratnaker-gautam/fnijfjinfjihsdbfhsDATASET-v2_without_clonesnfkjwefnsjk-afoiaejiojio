//GPT-4o-mini DATASET v1.0 Category: Drone Remote Control ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define PORT "/dev/ttyUSB0" // Adjust to the correct port for your drone
#define BAUD_RATE B9600     // Check the baud rate of your drone
#define BUFFER_SIZE 256

// Function to set terminal attributes
void set_terminal_mode() {
    struct termios newt;
    tcgetattr(STDIN_FILENO, &newt);
    newt.c_lflag &= ~(ICANON | ECHO); // Disabling canonical mode and echo
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
}

// Function to reset terminal mode
void reset_terminal_mode() {
    struct termios oldt;
    tcgetattr(STDIN_FILENO, &oldt);
    oldt.c_lflag |= (ICANON | ECHO);  // Re-enable canonical mode and echo
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
}

// Function to read input character without waiting for Enter key
char getch() {
    char buf = 0;
    struct termios old = {0};
    if(tcgetattr(STDIN_FILENO, &old) < 0)
        perror ("tcgetattr()");
    old.c_lflag &= ~ICANON; // Disabling canonical mode
    old.c_lflag &= ~ECHO;   // Disabling echo
    tcsetattr(STDIN_FILENO, TCSANOW, &old);
    if(read(STDIN_FILENO, &buf, 1) < 0)
        perror ("read()");
    old.c_lflag |= ICANON;  // Re-enable canonical mode
    old.c_lflag |= ECHO;    // Re-enable echo
    tcsetattr(STDIN_FILENO, TCSANOW, &old);
    return (buf);
}

// Function to send command to the drone
void send_drone_command(int serial_port, const char *command) {
    write(serial_port, command, strlen(command));
    printf("Command sent: %s\n", command);
}

// Function to establish a connection to the drone
int connect_drone() {
    int serial_port = open(PORT, O_RDWR | O_NOCTTY);
    if (serial_port < 0) {
        perror("Failed to open serial port");
        exit(EXIT_FAILURE);
    }

    struct termios options;
    tcgetattr(serial_port, &options);
    options.c_cflag = BAUD_RATE | CS8 | CLOCAL | CREAD;
    options.c_iflag = IGNPAR;
    options.c_oflag = 0;
    options.c_lflag = 0; // Non-canonical mode
    tcflush(serial_port, TCIFLUSH);
    tcsetattr(serial_port, TCSANOW, &options);
    
    printf("Connected to drone on %s\n", PORT);
    return serial_port;
}

// Main function to control the drone
int main() {
    set_terminal_mode();
    int serial_port = connect_drone();

    printf("Drone Remote Control Terminal\n");
    printf("Use WASD keys to control the drone:\n");
    printf("W: Move Up\n");
    printf("A: Move Left\n");
    printf("S: Move Down\n");
    printf("D: Move Right\n");
    printf("Q: Quit\n");

    char command[BUFFER_SIZE];
    while (1) {
        char key = getch();
        
        switch (key) {
            case 'w':
                snprintf(command, sizeof(command), "UP\n");
                send_drone_command(serial_port, command);
                break;
            case 'a':
                snprintf(command, sizeof(command), "LEFT\n");
                send_drone_command(serial_port, command);
                break;
            case 's':
                snprintf(command, sizeof(command), "DOWN\n");
                send_drone_command(serial_port, command);
                break;
            case 'd':
                snprintf(command, sizeof(command), "RIGHT\n");
                send_drone_command(serial_port, command);
                break;
            case 'q':
                snprintf(command, sizeof(command), "QUIT\n");
                send_drone_command(serial_port, command);
                printf("Exiting...\n");
                goto clean_exit;
            default:
                printf("Unknown command: %c\n", key);
                break;
        }
    }

clean_exit:
    close(serial_port);
    reset_terminal_mode();
    return 0;
}