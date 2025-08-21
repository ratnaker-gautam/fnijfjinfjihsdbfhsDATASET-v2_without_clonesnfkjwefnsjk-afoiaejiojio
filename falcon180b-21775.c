//Falcon-180B DATASET v1.0 Category: Smart home light control ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>
#include <termios.h>

#define BAUDRATE B9600
#define DEVICE "/dev/ttyUSB0"
#define LIGHTS "ABCDEFGHIJKLMNOPQRSTUVWXYZ"

int main()
{
    int fd;
    struct termios options;

    fd = open(DEVICE, O_RDWR | O_NOCTTY | O_NDELAY);
    if (fd == -1)
    {
        perror("Error opening device");
        exit(1);
    }

    if (tcgetattr(fd, &options)!= 0)
    {
        perror("Error getting device attributes");
        exit(1);
    }

    cfsetispeed(&options, BAUDRATE);
    cfsetospeed(&options, BAUDRATE);

    options.c_cflag &= ~(CSIZE | PARENB);
    options.c_cflag |= CS8 | CLOCAL | CREAD;

    if (tcsetattr(fd, TCSANOW, &options)!= 0)
    {
        perror("Error setting device attributes");
        exit(1);
    }

    printf("Post-Apocalyptic Smart Home Light Control\n");
    printf("---------------------------------------\n");
    printf("Welcome to the future of home automation.\n");
    printf("We hope you enjoy your stay.\n");

    while (1)
    {
        char input[100];
        printf("Enter command: ");
        fgets(input, sizeof(input), stdin);

        if (strcmp(input, "on") == 0)
        {
            for (int i = 0; i < strlen(LIGHTS); i++)
            {
                write(fd, &LIGHTS[i], 1);
            }
        }
        else if (strcmp(input, "off") == 0)
        {
            for (int i = 0; i < strlen(LIGHTS); i++)
            {
                write(fd, &LIGHTS[i], 1);
            }
        }
        else if (strcmp(input, "dim") == 0)
        {
            printf("Enter dimming percentage (0-100): ");
            fgets(input, sizeof(input), stdin);
            int percentage = atoi(input);

            for (int i = 0; i < strlen(LIGHTS); i++)
            {
                int brightness = (int) ((double) percentage / 100 * 255);
                write(fd, &brightness, 1);
            }
        }
        else if (strcmp(input, "exit") == 0)
        {
            printf("Exiting program...\n");
            break;
        }
    }

    close(fd);
    return 0;
}