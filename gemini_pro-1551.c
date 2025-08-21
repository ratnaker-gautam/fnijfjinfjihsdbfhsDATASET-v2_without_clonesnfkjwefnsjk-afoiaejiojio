//GEMINI-pro DATASET v1.0 Category: File Backup System ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#define MAXSIZE 1024

void usage(char *prog) {
    fprintf(stderr, "Usage: %s [-d directory] [-f file]\n", prog);
    exit(1);
}

int main(int argc, char *argv[]) {
    int opt;
    char *dir = NULL;
    char *file = NULL;
    int fd;
    char buf[MAXSIZE];
    struct stat st;

    while ((opt = getopt(argc, argv, "d:f:")) != -1) {
        switch (opt) {
            case 'd':
                dir = optarg;
                break;
            case 'f':
                file = optarg;
                break;
            default:
                usage(argv[0]);
        }
    }

    if (dir == NULL || file == NULL) {
        usage(argv[0]);
    }

    if (stat(file, &st) == -1) {
        perror("stat");
        exit(1);
    }

    if ((fd = open(file, O_RDONLY)) == -1) {
        perror("open");
        exit(1);
    }

    if (mkdir(dir, 0755) == -1) {
        perror("mkdir");
        exit(1);
    }

    while (read(fd, buf, MAXSIZE) > 0) {
        char *p = strrchr(file, '/');
        char *newfile = malloc(strlen(dir) + strlen(p) + 1);
        strcpy(newfile, dir);
        strcat(newfile, p);

        if ((fd = open(newfile, O_WRONLY | O_CREAT | O_TRUNC, st.st_mode)) == -1) {
            perror("open");
            exit(1);
        }

        if (write(fd, buf, strlen(buf)) == -1) {
            perror("write");
            exit(1);
        }

        close(fd);
        free(newfile);
    }

    close(fd);
    return 0;
}