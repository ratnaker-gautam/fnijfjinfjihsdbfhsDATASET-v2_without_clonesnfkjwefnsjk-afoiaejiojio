//Falcon-180B DATASET v1.0 Category: System administration ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <string.h>

#define BUF_SIZE 1024
#define MAX_LINE_LEN 512

int main() {
    char input_buf[BUF_SIZE];
    char *output_buf = NULL;
    size_t buf_len = 0;
    ssize_t read_len;
    int fd;
    int ret;

    fd = open("input.txt", O_RDONLY);
    if (fd == -1) {
        perror("open");
        exit(EXIT_FAILURE);
    }

    while ((read_len = read(fd, input_buf, BUF_SIZE)) > 0) {
        input_buf[read_len] = '\0';
        buf_len += read_len;
        output_buf = realloc(output_buf, buf_len + 1);
        if (output_buf == NULL) {
            perror("realloc");
            exit(EXIT_FAILURE);
        }
        strcat(output_buf, input_buf);
    }

    close(fd);

    fd = open("output.txt", O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (fd == -1) {
        perror("open");
        exit(EXIT_FAILURE);
    }

    ret = write(fd, output_buf, buf_len);
    if (ret == -1) {
        perror("write");
        exit(EXIT_FAILURE);
    }

    close(fd);

    printf("Done.\n");

    return 0;
}