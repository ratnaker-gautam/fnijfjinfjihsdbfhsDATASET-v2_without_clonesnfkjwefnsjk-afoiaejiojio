//GEMINI-pro DATASET v1.0 Category: Interprocess communication ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <errno.h>
#include <sys/file.h>

int main() {
    int fd, ret;
    char buf[1024];
    struct flock lock;

    // Open the file for reading and writing
    fd = open("file.txt", O_RDWR);
    if (fd == -1) {
        perror("open");
        return EXIT_FAILURE;
    }

    // Lock the file for exclusive access
    lock.l_type = F_WRLCK;
    lock.l_whence = SEEK_SET;
    lock.l_start = 0;
    lock.l_len = 0;
    ret = fcntl(fd, F_SETLK, &lock);
    if (ret == -1) {
        perror("fcntl");
        return EXIT_FAILURE;
    }

    // Read the file
    ret = read(fd, buf, sizeof(buf));
    if (ret == -1) {
        perror("read");
        return EXIT_FAILURE;
    }

    // Write to the file
    ret = write(fd, "Hello, world!\n", strlen("Hello, world!\n"));
    if (ret == -1) {
        perror("write");
        return EXIT_FAILURE;
    }

    // Unlock the file
    lock.l_type = F_UNLCK;
    ret = fcntl(fd, F_SETLK, &lock);
    if (ret == -1) {
        perror("fcntl");
        return EXIT_FAILURE;
    }

    // Close the file
    close(fd);

    return EXIT_SUCCESS;
}