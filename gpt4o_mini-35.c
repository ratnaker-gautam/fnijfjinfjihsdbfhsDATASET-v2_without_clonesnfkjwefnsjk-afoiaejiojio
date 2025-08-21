//GPT-4o-mini DATASET v1.0 Category: Drone Remote Control ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <string.h>

#define DRONE_NAME "ShapeShifter"
#define PORT "/dev/ttyUSB0"
#define BAUD_RATE 9600

// Function prototypes
void initSerial();
void closeSerial();
int getKey();
void sendCommand(char *command);

// Global variables
int serial_port;

int main() {
    char command[50];
    char instruction[100];
    int running = 1;

    initSerial();

    printf("Welcome to the %s Drone Remote Control\n", DRONE_NAME);
    printf("Commands:\n");
    printf("1 - Take off\n");
    printf("2 - Land\n");
    printf("3 - Move Forward\n");
    printf("4 - Move Backward\n");
    printf("5 - Turn Left\n");
    printf("6 - Turn Right\n");
    printf("7 - Change shape\n");
    printf("8 - Exit\n");

    while (running) {
        printf("\nEnter your command: ");
        fgets(instruction, 100, stdin);

        switch (instruction[0]) {
            case '1':
                strcpy(command, "TAKEOFF");
                break;
            case '2':
                strcpy(command, "LAND");
                break;
            case '3':
                strcpy(command, "FORWARD");
                break;
            case '4':
                strcpy(command, "BACKWARD");
                break;
            case '5':
                strcpy(command, "LEFT");
                break;
            case '6':
                strcpy(command, "RIGHT");
                break;
            case '7':
                strcpy(command, "CHANGE_SHAPE");
                break;
            case '8':
                running = 0;
                strcpy(command, "EXIT");
                break;
            default:
                printf("Invalid command. Please try again!\n");
                continue;
        }

        sendCommand(command);

        if (running) {
            printf("Command '%s' sent to the drone.\n", command);
        } else {
            printf("Exiting control. Goodbye!\n");
        }
    }

    closeSerial();
    return 0;
}

void initSerial() {
    // Open the serial port
    serial_port = open(PORT, O_RDWR | O_NOCTTY | O_NDELAY);
    
    if (serial_port == -1) {
        perror("Unable to open serial port");
        exit(1);
    }

    struct termios options;
    tcgetattr(serial_port, &options);
    options.c_cflag = BAUD_RATE | CS8 | CLOCAL | CREAD;
    options.c_iflag = IGNPAR;
    options.c_oflag = 0;
    options.c_lflag = 0;

    // Set the new options for the serial port
    tcflush(serial_port, TCIFLUSH);
    tcsetattr(serial_port, TCSANOW, &options);
}

void closeSerial() {
    close(serial_port);
}

void sendCommand(char *command) {
    write(serial_port, command, strlen(command));
}