//MISTRAL-7B DATASET v1.0 Category: Recursive ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <string.h>
#include <errno.h>
#include <time.h>
#include <signal.h>

#define MAX_NUM 1000000
#define FILE_NAME "isprime.log"

bool is_prime(unsigned int num) {
    if (num <= 1) return false;
    if (num == 2) return true;
    if (num % 2 == 0) return false;

    unsigned int i;
    for (i = 3; i * i <= num; i += 2) {
        if (num % i == 0) return false;
    }

    return true;
}

void log_message(unsigned int num, bool is_prime) {
    time_t now;
    struct tm *tm;
    char buf[128];

    time(&now);
    tm = localtime(&now);

    snprintf(buf, sizeof(buf), "%s: num=%u is_prime=%s\n", ctime(&now), num, is_prime ? "true" : "false");

    int fd = open(FILE_NAME, O_WRONLY | O_APPEND | O_CREAT, S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH);
    if (fd < 0) {
        perror("open");
        exit(EXIT_FAILURE);
    }

    if (write(fd, buf, strlen(buf)) < 0) {
        perror("write");
        exit(EXIT_FAILURE);
    }

    close(fd);
}

void recursive_check_prime(unsigned int num) {
    if (is_prime(num)) {
        log_message(num, true);
        if (num == MAX_NUM) exit(EXIT_SUCCESS);
        recursive_check_prime(num + 1);
    } else {
        log_message(num, false);
        if (num == MAX_NUM) exit(EXIT_FAILURE);
        recursive_check_prime(num + 2);
    }
}

int main() {
    signal(SIGINT, SIG_IGN);
    signal(SIGTERM, SIG_IGN);

    if (access(FILE_NAME, F_OK) != -1) {
        unlink(FILE_NAME);
    }

    recursive_check_prime(1);

    return EXIT_SUCCESS;
}