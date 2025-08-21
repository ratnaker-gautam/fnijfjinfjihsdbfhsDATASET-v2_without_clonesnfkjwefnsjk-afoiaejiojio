//Falcon-180B DATASET v1.0 Category: Drone Remote Control ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <errno.h>

#define BAUDRATE B9600
#define DATA_BITS 8
#define PARITY 'N'
#define STOP_BITS 1

#define TRUE 1
#define FALSE 0
#define OK 0
#define ERROR -1

int fd;
struct termios oldtio, newtio;

void setup_port(speed_t baudrate)
{
    tcgetattr(fd, &oldtio);

    newtio = oldtio;
    newtio.c_cflag = baudrate | CS8 | CREAD | CLOCAL;
    newtio.c_iflag = IGNPAR;
    newtio.c_oflag = 0;
    newtio.c_lflag = 0;

    tcsetattr(fd, TCSANOW, &newtio);
}

void send_command(char *cmd)
{
    write(fd, cmd, strlen(cmd));
    write(fd, "\r", 1);
}

int read_response(char *buf, int max_size)
{
    int count = 0;
    char ch;

    while (count < max_size && (ch = getchar())!= '\n') {
        if (ch!= '\r') {
            buf[count++] = ch;
        }
    }

    buf[count] = '\0';

    return count;
}

int main()
{
    fd = open("/dev/ttyS0", O_RDWR | O_NOCTTY | O_NDELAY);

    if (fd == -1) {
        printf("Error opening serial port\n");
        return ERROR;
    }

    setup_port(BAUDRATE);

    printf("Drone Remote Control\n");

    while (TRUE) {
        char cmd[64];
        int len;

        printf("Enter command: ");
        fgets(cmd, sizeof(cmd), stdin);

        len = strlen(cmd);
        if (len > 0 && cmd[len - 1] == '\n') {
            cmd[--len] = '\0';
        }

        send_command(cmd);

        len = read_response(cmd, sizeof(cmd));
        printf("Response: %s\n", cmd);

        if (strcmp(cmd, "EXIT") == 0) {
            break;
        }
    }

    close(fd);
    return OK;
}