//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <termios.h>

#define BAUDRATE B9600
#define PORT "/dev/ttyS0" //Change this to your serial port

void set_serial_port_attributes(int fd) {
    struct termios options;

    tcgetattr(fd, &options); //Get current serial port options
    options.c_cflag = BAUDRATE | CS8 | CLOCAL | CREAD; //Set baud rate and other options
    tcsetattr(fd, TCSANOW, &options); //Set new options
}

int main() {
    int fd;
    char data;

    fd = open(PORT, O_RDWR); //Open serial port in read/write mode
    if (fd == -1) {
        printf("Error opening serial port\n");
        exit(1);
    }

    set_serial_port_attributes(fd); //Set serial port attributes

    while (1) {
        read(fd, &data, 1); //Read data from serial port

        if (data == 'R') { //If data received is 'R'
            printf("Red light on\n"); //Print "Red light on"
            system("gpio write 4 1"); //Turn on red light using GPIO pin 4
        } else if (data == 'G') { //If data received is 'G'
            printf("Green light on\n"); //Print "Green light on"
            system("gpio write 17 1"); //Turn on green light using GPIO pin 17
        } else if (data == 'Y') { //If data received is 'Y'
            printf("Yellow light on\n"); //Print "Yellow light on"
            system("gpio write 27 1"); //Turn on yellow light using GPIO pin 27
        } else if (data == 'O') { //If data received is 'O'
            printf("All lights off\n"); //Print "All lights off"
            system("gpio write 4 0"); //Turn off red light using GPIO pin 4
            system("gpio write 17 0"); //Turn off green light using GPIO pin 17
            system("gpio write 27 0"); //Turn off yellow light using GPIO pin 27
        }
    }

    return 0;
}