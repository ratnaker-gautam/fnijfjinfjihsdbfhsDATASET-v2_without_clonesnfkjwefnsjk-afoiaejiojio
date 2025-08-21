//Falcon-180B DATASET v1.0 Category: Smart home automation ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/ioctl.h>
#include <errno.h>
#include <termios.h>

#define BAUD B9600
#define DEV "/dev/ttyUSB0"
#define MAX_DATA 1024

int fd;
char data[MAX_DATA];

void init_serial() {
    struct termios options;
    memset(&options, 0, sizeof(options));
    options.c_cflag = BAUD | CS8 | CREAD | CLOCAL;
    options.c_iflag = IGNBRK;
    tcsetattr(fd, TCSANOW, &options);
}

void send_command(char* cmd) {
    write(fd, cmd, strlen(cmd));
    usleep(100000);
}

int main() {
    fd = open(DEV, O_RDWR);
    if (fd < 0) {
        printf("Error opening serial port %s\n", DEV);
        return 1;
    }
    init_serial();
    while (1) {
        memset(data, 0, MAX_DATA);
        int bytes_read = read(fd, data, MAX_DATA);
        if (bytes_read > 0) {
            printf("Received: %s\n", data);
            if (strstr(data, "ON")!= NULL) {
                send_command("LIGHT ON");
            } else if (strstr(data, "OFF")!= NULL) {
                send_command("LIGHT OFF");
            }
        }
    }
    return 0;
}