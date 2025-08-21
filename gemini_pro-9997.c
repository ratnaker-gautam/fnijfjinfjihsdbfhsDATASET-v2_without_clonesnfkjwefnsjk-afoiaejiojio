//GEMINI-pro DATASET v1.0 Category: Data recovery tool ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <string.h>
#include <sys/stat.h>

#define BUF_SIZE 4096

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    int fd = open(argv[1], O_RDONLY);
    if (fd == -1) {
        perror("open");
        return EXIT_FAILURE;
    }

    struct stat st;
    if (fstat(fd, &st) == -1) {
        perror("fstat");
        close(fd);
        return EXIT_FAILURE;
    }

    char *buf = malloc(st.st_size);
    if (buf == NULL) {
        perror("malloc");
        close(fd);
        return EXIT_FAILURE;
    }

    if (read(fd, buf, st.st_size) == -1) {
        perror("read");
        close(fd);
        free(buf);
        return EXIT_FAILURE;
    }

    close(fd);

    // Write the recovered data to a new file.

    FILE *fp = fopen("recovered.txt", "w");
    if (fp == NULL) {
        perror("fopen");
        free(buf);
        return EXIT_FAILURE;
    }

    if (fwrite(buf, st.st_size, 1, fp) != 1) {
        perror("fwrite");
        fclose(fp);
        free(buf);
        return EXIT_FAILURE;
    }

    fclose(fp);
    free(buf);

    printf("Data recovered successfully to file recovered.txt\n");
    return EXIT_SUCCESS;
}