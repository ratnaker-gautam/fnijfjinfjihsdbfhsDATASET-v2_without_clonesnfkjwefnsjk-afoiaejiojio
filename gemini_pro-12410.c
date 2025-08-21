//GEMINI-pro DATASET v1.0 Category: System boot optimizer ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/stat.h>
#include <fcntl.h>

#define BOOT_OPTIMIZER_FILE "/proc/sys/kernel/boot_optimizer"

int main(int argc, char **argv)
{
    int fd, ret;
    char buf[1024];

    if (argc != 2) {
        fprintf(stderr, "Usage: %s <on|off>\n", argv[0]);
        return EXIT_FAILURE;
    }

    fd = open(BOOT_OPTIMIZER_FILE, O_RDWR);
    if (fd < 0) {
        perror("open");
        return EXIT_FAILURE;
    }

    ret = read(fd, buf, sizeof(buf));
    if (ret < 0) {
        perror("read");
        close(fd);
        return EXIT_FAILURE;
    }

    if (strcmp(argv[1], "on") == 0) {
        if (write(fd, "1", 1) != 1) {
            perror("write");
            close(fd);
            return EXIT_FAILURE;
        }
    } else if (strcmp(argv[1], "off") == 0) {
        if (write(fd, "0", 1) != 1) {
            perror("write");
            close(fd);
            return EXIT_FAILURE;
        }
    } else {
        fprintf(stderr, "Invalid argument: %s\n", argv[1]);
        close(fd);
        return EXIT_FAILURE;
    }

    close(fd);

    return EXIT_SUCCESS;
}