//GEMINI-pro DATASET v1.0 Category: Drone Remote Control ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <termios.h>
#include <signal.h>

#define BAUDRATE B115200
#define DEVICE "/dev/ttyACM0"
#define MAX_BUFFER_SIZE 1024

int fd;
struct termios oldtio, newtio;

void restore_terminal_settings(void)
{
    tcsetattr(fd, TCSANOW, &oldtio);
}

void handle_sigint(int signum)
{
    restore_terminal_settings();
    exit(0);
}

int main(void)
{
    int n, i;
    unsigned char buffer[MAX_BUFFER_SIZE];

    fd = open(DEVICE, O_RDWR | O_NOCTTY);
    if (fd < 0) {
        perror(DEVICE);
        exit(1);
    }

    tcgetattr(fd, &oldtio);
    newtio.c_cflag = BAUDRATE | CS8 | CLOCAL | CREAD;
    newtio.c_iflag = IGNPAR | ICRNL;
    newtio.c_oflag = 0;
    newtio.c_lflag = ICANON;
    newtio.c_cc[VMIN] = 1;
    newtio.c_cc[VTIME] = 0;

    tcflush(fd, TCIFLUSH);
    tcsetattr(fd, TCSANOW, &newtio);

    signal(SIGINT, handle_sigint);

    while (1) {
        n = read(fd, buffer, MAX_BUFFER_SIZE);
        if (n < 0) {
            perror("read");
            restore_terminal_settings();
            exit(1);
        }

        for (i = 0; i < n; i++) {
            printf("%02x ", buffer[i]);
        }

        printf("\n");
    }

    restore_terminal_settings();
    return 0;
}