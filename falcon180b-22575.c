//Falcon-180B DATASET v1.0 Category: Drone Remote Control ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>
#include <unistd.h>
#include <fcntl.h>
#include <termios.h>
#include <sys/ioctl.h>

#define BAUDRATE B9600
#define DEV_NAME "/dev/ttyUSB0"
#define MAX_DATA 100

int fd;
struct termios options;
char data[MAX_DATA];

void init_serial() {
    fd = open(DEV_NAME, O_RDWR | O_NOCTTY | O_NDELAY);
    if (fd == -1) {
        printf("Error opening %s\n", DEV_NAME);
        exit(1);
    }

    memset(&options, 0, sizeof(options));
    options.c_cflag = BAUDRATE | CS8 | CLOCAL | CREAD;
    options.c_iflag = IGNPAR;
    options.c_oflag = 0;
    options.c_lflag = 0;
    options.c_cc[VTIME] = 0;
    options.c_cc[VMIN] = 1;

    tcsetattr(fd, TCSANOW, &options);
}

void send_command(char *cmd) {
    write(fd, cmd, strlen(cmd));
    usleep(100000);
}

void read_data() {
    int n = read(fd, data, MAX_DATA);
    if (n > 0) {
        data[n] = '\0';
        printf("%s\n", data);
    }
}

int main() {
    init_serial();

    char cmd[20] = "AT\r";
    send_command(cmd);
    usleep(100000);

    char *commands[] = {
        "AT\r",
        "AT+CIPMUX=1\r",
        "AT+CIPSERVER=1,80\r",
        "AT+CIPSTART=1,TCP,127.0.0.1,5000\r",
        "AT+CIPSEND=1,5\rHello, World!\r",
        "AT+CIPCLOSE=1\r"
    };

    for (int i = 0; i < sizeof(commands) / sizeof(commands[0]); i++) {
        send_command(commands[i]);
        usleep(100000);
    }

    close(fd);
    return 0;
}