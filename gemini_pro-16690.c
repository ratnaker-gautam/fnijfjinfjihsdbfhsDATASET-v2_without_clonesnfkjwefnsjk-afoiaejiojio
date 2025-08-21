//GEMINI-pro DATASET v1.0 Category: System administration ; Style: Donald Knuth
/*
 * TAOCP-style C program to administer the system.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <errno.h>

#define MAX_CMD_LEN    1024

int main(int argc, char *argv[])
{
    char cmd[MAX_CMD_LEN];
    int fd;

    if (argc < 2) {
        fprintf(stderr, "Usage: %s <command>\n", argv[0]);
        return EXIT_FAILURE;
    }

    snprintf(cmd, sizeof(cmd), "%s %s", argv[1], argv[2]);

    fd = open("/dev/null", O_WRONLY);
    if (fd < 0) {
        perror("open");
        return EXIT_FAILURE;
    }

    if (dup2(fd, STDOUT_FILENO) < 0) {
        perror("dup2");
        return EXIT_FAILURE;
    }

    if (dup2(fd, STDERR_FILENO) < 0) {
        perror("dup2");
        return EXIT_FAILURE;
    }

    close(fd);

    if (system(cmd) < 0) {
        perror("system");
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}