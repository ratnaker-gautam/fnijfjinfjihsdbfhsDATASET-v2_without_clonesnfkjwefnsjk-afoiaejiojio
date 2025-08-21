//Falcon-180B DATASET v1.0 Category: Cat Language Translator ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <errno.h>
#include <unistd.h>
#include <fcntl.h>
#include <termios.h>
#include <sys/ioctl.h>
#include <sys/select.h>
#include <sys/time.h>
#include <sys/socket.h>
#include <netdb.h>
#include <arpa/inet.h>
#include <pthread.h>

#define BUF_SIZE 1024

struct termios init_termios;
int fd;

void set_termios() {
    tcgetattr(fd, &init_termios);
    init_termios.c_iflag = IGNBRK;
    init_termios.c_oflag = 0;
    init_termios.c_cflag = CS8 | CREAD | CLOCAL;
    init_termios.c_lflag = 0;
    tcsetattr(fd, TCSANOW, &init_termios);
}

void reset_termios() {
    tcsetattr(fd, TCSANOW, &init_termios);
}

void *thread_func(void *arg) {
    char buf[BUF_SIZE];
    int n;

    while ((n = read(fd, buf, BUF_SIZE)) > 0) {
        buf[n] = '\0';
        printf("%s", buf);
    }

    return NULL;
}

int main() {
    fd = open("/dev/ttyS0", O_RDWR | O_NOCTTY | O_NDELAY);

    if (fd == -1) {
        perror("open");
        exit(1);
    }

    set_termios();

    create_thread();

    close(fd);

    return 0;
}

void create_thread() {
    pthread_t thread_id;
    pthread_create(&thread_id, NULL, thread_func, NULL);
}