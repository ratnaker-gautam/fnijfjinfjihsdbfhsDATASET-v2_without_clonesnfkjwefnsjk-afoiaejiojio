//GEMINI-pro DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <termios.h>

#define KEY_UP    126
#define KEY_DOWN  125
#define KEY_LEFT  123
#define KEY_RIGHT 124

struct termios orig_tios;

void reset_terminal() {
    tcsetattr(STDIN_FILENO, TCSANOW, &orig_tios);
}

void atexit_handler() {
    reset_terminal();
}

void set_nonblocking(int fd) {
    int flags = fcntl(fd, F_GETFL);
    if (flags == -1) {
        perror("fcntl F_GETFL");
        exit(1);
    }
    flags |= O_NONBLOCK;
    if (fcntl(fd, F_SETFL, flags) == -1) {
        perror("fcntl F_SETFL");
        exit(1);
    }
}

int read_char() {
    int c = fgetc(stdin);
    if (c == '\n') {
        c = '\r';
    }
    return c;
}

int main(int argc, char **argv) {
    int fd;
    char *dev = "/dev/ttyACM0";
    struct termios tios;
    int c;
    
    if (argc > 1) {
        dev = argv[1];
    }

    fd = open(dev, O_RDWR | O_NOCTTY);
    if (fd < 0) {
        perror("open");
        exit(1);
    }

    tcgetattr(STDIN_FILENO, &orig_tios);
    tcgetattr(fd, &tios);
    cfsetispeed(&tios, B9600);
    cfsetospeed(&tios, B9600);
    tios.c_cflag |= (CLOCAL | CREAD);
    tios.c_cflag &= ~PARENB;
    tios.c_cflag &= ~CSTOPB;
    tios.c_cflag &= ~CSIZE;
    tios.c_cflag |= CS8;
    tios.c_cc[VMIN] = 1;
    tios.c_cc[VTIME] = 0;
    tcsetattr(fd, TCSANOW, &tios);

    atexit(reset_terminal);
    set_nonblocking(fd);

    while (1) {
        c = read_char();
        switch (c) {
            case KEY_UP:
                write(fd, "w", 1);
                break;
            case KEY_DOWN:
                write(fd, "s", 1);
                break;
            case KEY_LEFT:
                write(fd, "a", 1);
                break;
            case KEY_RIGHT:
                write(fd, "d", 1);
                break;
            case '\r':
            case '\n':
                write(fd, "x", 1);
                break;
            case 'q':
                reset_terminal();
                exit(0);
        }
    }
    return 0;
}