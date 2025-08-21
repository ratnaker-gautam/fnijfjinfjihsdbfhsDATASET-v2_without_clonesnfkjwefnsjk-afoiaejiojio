//Falcon2-11B DATASET v1.0 Category: Temperature monitor ; Style: peaceful
#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <stdlib.h>
#include <string.h>
#include <termios.h>
#include <poll.h>

void print_temp() {
    FILE *fp;
    char buf[100];

    fp = fopen("/sys/class/thermal/thermal_zone0/temp", "r");
    if (fp == NULL) {
        printf("Unable to open file /sys/class/thermal/thermal_zone0/temp\n");
        return;
    }

    fgets(buf, sizeof(buf), fp);
    fclose(fp);

    printf("CPU temperature: %s\n", buf);
}

int main(int argc, char *argv[]) {
    struct termios old_term, new_term;
    int i;

    tcgetattr(STDIN_FILENO, &old_term);

    new_term = old_term;
    new_term.c_lflag &= ~(ICANON | ECHO);

    tcsetattr(STDIN_FILENO, TCSANOW, &new_term);

    struct pollfd fds[1];
    fds[0].fd = STDIN_FILENO;
    fds[0].events = POLLIN;

    while (1) {
        int ret = poll(fds, 1, 100);
        if (ret < 0) {
            perror("poll");
            return 1;
        }

        if (fds[0].revents & POLLIN) {
            char c;
            read(STDIN_FILENO, &c, 1);

            if (c == 'q') {
                tcsetattr(STDIN_FILENO, TCSANOW, &old_term);
                break;
            }
        }

        print_temp();
    }

    tcsetattr(STDIN_FILENO, TCSANOW, &old_term);

    return 0;
}