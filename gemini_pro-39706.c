//GEMINI-pro DATASET v1.0 Category: File Backup System ; Style: minimalist
#define _POSIX_C_SOURCE 200809L
#define _DEFAULT_SOURCE
#define _BSD_SOURCE
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <stdio.h>
#include <unistd.h>
#include <errno.h>

int main(void)
{
    const char *filename = "test.txt";
    struct stat st;
    int fd, fd2;

    if ((fd = open(filename, O_RDONLY)) < 0)
        goto err;

    if (fstat(fd, &st) < 0)
        goto err;

    if ((fd2 = open("backup.txt", O_WRONLY | O_CREAT | O_TRUNC, st.st_mode)) < 0)
        goto err;

    if (ftruncate(fd2, st.st_size) < 0)
        goto err;

    if (copy_fd(fd, fd2, st.st_size) < 0)
        goto err;

    fchmod(fd2, st.st_mode);

    close(fd);
    close(fd2);

    return 0;

err:
    perror("error");
    if (fd >= 0)
        close(fd);
    if (fd2 >= 0)
        close(fd2);
    return 1;
}

int copy_fd(int fd1, int fd2, size_t size)
{
    char buf[1024];
    ssize_t n;

    while (size > 0) {
        if (size < sizeof(buf))
            n = read(fd1, buf, size);
        else
            n = read(fd1, buf, sizeof(buf));

        if (n < 0)
            return n;

        if (write(fd2, buf, n) < 0)
            return -1;

        size -= n;
    }

    return 0;
}