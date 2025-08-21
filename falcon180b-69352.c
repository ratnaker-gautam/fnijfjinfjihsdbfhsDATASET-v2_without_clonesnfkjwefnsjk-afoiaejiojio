//Falcon-180B DATASET v1.0 Category: System administration ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <errno.h>
#include <sys/ioctl.h>
#include <termios.h>

#define BUF_SIZE 1024

void system_info(void) {
    FILE *fp;
    char buf[BUF_SIZE];

    fp = fopen("/proc/cpuinfo", "r");
    if (fp == NULL) {
        perror("fopen");
        exit(1);
    }

    while (fgets(buf, BUF_SIZE, fp)!= NULL) {
        printf("%s", buf);
    }

    fclose(fp);
}

int main(int argc, char *argv[]) {
    pid_t pid;
    int status;

    if (argc < 2) {
        printf("Usage: %s command\n", argv[0]);
        return 1;
    }

    pid = fork();
    if (pid == -1) {
        perror("fork");
        return 1;
    } else if (pid == 0) {
        execlp(argv[1], argv[1], NULL);
        perror("execlp");
        exit(1);
    } else {
        waitpid(pid, &status, 0);
    }

    system_info();

    return 0;
}