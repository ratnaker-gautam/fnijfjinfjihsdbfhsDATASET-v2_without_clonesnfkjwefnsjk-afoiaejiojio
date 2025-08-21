//GEMINI-pro DATASET v1.0 Category: Robot movement control ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <termios.h>

int main(int argc, char *argv[])
{
    int fd;
    struct termios oldtio,newtio;

    if (argc != 2) {
        fprintf(stderr,"Usage: %s /dev/ttyUSB0\n", argv[0]);
        exit(1);
    }

    /* Open the serial port */
    fd = open(argv[1], O_RDWR | O_NOCTTY);
    if (fd < 0) {
        perror(argv[1]);
        exit(1);
    }

    /* Get the current terminal I/O settings */
    tcgetattr(fd, &oldtio);

    /* Set new terminal I/O settings */
    newtio.c_cflag = B9600 | CS8 | CLOCAL | CREAD;
    newtio.c_iflag = IGNPAR | ICRNL;
    newtio.c_oflag = 0;
    newtio.c_lflag = 0;
    tcflush(fd, TCIFLUSH);
    tcsetattr(fd, TCSANOW, &newtio);

    /* Write to the serial port */
    write(fd, "FHello", strlen("FHello"));

    /* Sleep for 1 second */
    sleep(1);

    /* Get the current terminal I/O settings */
    tcgetattr(fd, &oldtio);

    /* Restore the old terminal I/O settings */
    tcsetattr(fd, TCSANOW, &oldtio);

    /* Close the serial port */
    close(fd);

    return 0;
}