//Falcon-180B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <termios.h>
#include <string.h>

#define BAUDRATE B9600
#define DEVICE "/dev/ttyS0"
#define TRUE 1
#define FALSE 0
#define MAX_DATA_LENGTH 100

int main(void)
{
    int fd;
    struct termios options;

    // Open the serial port
    fd = open(DEVICE, O_RDWR);
    if(fd == -1)
    {
        printf("Error opening %s\n", DEVICE);
        exit(1);
    }

    // Configure the serial port
    memset(&options, 0, sizeof(options));
    options.c_cflag = BAUDRATE | CS8 | CLOCAL | CREAD;
    options.c_iflag = IGNPAR;
    options.c_oflag = 0;
    options.c_lflag = 0;
    options.c_cc[VMIN] = 1;
    options.c_cc[VTIME] = 10;

    if(tcsetattr(fd, TCSANOW, &options)!= 0)
    {
        printf("Error setting options for %s\n", DEVICE);
        exit(1);
    }

    // Main loop
    char data[MAX_DATA_LENGTH];
    while(TRUE)
    {
        // Read data from the serial port
        int bytes_read = read(fd, data, MAX_DATA_LENGTH);
        if(bytes_read <= 0)
        {
            printf("Error reading from %s\n", DEVICE);
            exit(1);
        }

        // Process the data
        data[bytes_read] = '\0';
        printf("Received: %s\n", data);

        // Send a response
        char response[MAX_DATA_LENGTH];
        strcpy(response, "ACK");
        write(fd, response, strlen(response));
    }

    close(fd);
    return 0;
}