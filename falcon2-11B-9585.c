//Falcon2-11B DATASET v1.0 Category: Drone Remote Control ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <string.h>
#include <termios.h>
#include <pthread.h>
#include <sys/ioctl.h>

int read_from_serial_port(int port, char *buf, int size) {
    struct termios options;
    int bytes_read = 0;
    int bytes_left = size;
    fd_set readfds;
    FD_ZERO(&readfds);
    FD_SET(port, &readfds);
    struct timeval tv;
    tv.tv_sec = 0;
    tv.tv_usec = 0;
    int ret = select(port+1, &readfds, NULL, NULL, &tv);
    if (ret == -1) {
        perror("select");
        return -1;
    }
    if (ret == 0) {
        return 0;
    }
    char *start = buf;
    while (bytes_left) {
        int n = read(port, start, bytes_left);
        if (n <= 0) {
            perror("read");
            return -1;
        }
        bytes_left -= n;
        start += n;
    }
    return bytes_read;
}

void write_to_serial_port(int port, char *buf, int size) {
    int bytes_written = 0;
    int bytes_left = size;
    while (bytes_left) {
        int n = write(port, buf, bytes_left);
        if (n <= 0) {
            perror("write");
            return;
        }
        bytes_left -= n;
        buf += n;
    }
}

void* control_drone(void* arg) {
    int port = 0;
    char command[64];
    char response[128];
    while (1) {
        if (read_from_serial_port(port, command, sizeof(command))!= sizeof(command)) {
            fprintf(stderr, "Error reading from serial port\n");
            continue;
        }
        if (strncmp(command, "takeoff", sizeof(command)-1) == 0) {
            fprintf(stderr, "Taking off\n");
            write_to_serial_port(port, "ok", 3);
        } else if (strncmp(command, "land", sizeof(command)-1) == 0) {
            fprintf(stderr, "Landing\n");
            write_to_serial_port(port, "ok", 3);
        } else if (strncmp(command, "forward", sizeof(command)-1) == 0) {
            fprintf(stderr, "Moving forward\n");
            write_to_serial_port(port, "ok", 3);
        } else if (strncmp(command, "backward", sizeof(command)-1) == 0) {
            fprintf(stderr, "Moving backward\n");
            write_to_serial_port(port, "ok", 3);
        } else if (strncmp(command, "left", sizeof(command)-1) == 0) {
            fprintf(stderr, "Rotating left\n");
            write_to_serial_port(port, "ok", 3);
        } else if (strncmp(command, "right", sizeof(command)-1) == 0) {
            fprintf(stderr, "Rotating right\n");
            write_to_serial_port(port, "ok", 3);
        } else if (strncmp(command, "up", sizeof(command)-1) == 0) {
            fprintf(stderr, "Moving up\n");
            write_to_serial_port(port, "ok", 3);
        } else if (strncmp(command, "down", sizeof(command)-1) == 0) {
            fprintf(stderr, "Moving down\n");
            write_to_serial_port(port, "ok", 3);
        } else {
            fprintf(stderr, "Unknown command: %s\n", command);
        }
    }
}

int main(int argc, char **argv) {
    if (argc!= 2) {
        fprintf(stderr, "Usage: %s <serial-port>\n", argv[0]);
        return 1;
    }
    int port = atoi(argv[1]);
    if (port < 0 || port >= 256) {
        fprintf(stderr, "Invalid port number\n");
        return 1;
    }
    struct termios options;
    tcgetattr(port, &options);
    options.c_lflag &= ~(ICANON | ECHO);
    options.c_cflag &= ~(CSTOPB | PARENB);
    options.c_cflag |= CS8;
    options.c_iflag &= ~(INPCK | ISTRIP);
    options.c_iflag &= ~(IXON | IXOFF | IXANY);
    options.c_oflag &= ~OPOST;
    options.c_cc[VMIN] = 1;
    options.c_cc[VTIME] = 0;
    tcsetattr(port, TCSANOW, &options);
    pthread_t thread;
    pthread_create(&thread, NULL, control_drone, NULL);
    pthread_detach(thread);
    return 0;
}