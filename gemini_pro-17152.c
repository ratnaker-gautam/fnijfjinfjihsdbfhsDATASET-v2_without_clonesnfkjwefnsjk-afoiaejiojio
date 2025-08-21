//GEMINI-pro DATASET v1.0 Category: Antivirus scanner ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <errno.h>

#define BUFFER_SIZE 4096

static const char *VIRUS_SIGNATURE = "EVIL";

int scan_file(const char *filename) {
    int fd, bytes_read;
    char buffer[BUFFER_SIZE];

    fd = open(filename, O_RDONLY);
    if (fd == -1) {
        perror("open");
        return -1;
    }

    while ((bytes_read = read(fd, buffer, BUFFER_SIZE)) > 0) {
        if (strstr(buffer, VIRUS_SIGNATURE) != NULL) {
            close(fd);
            return 1;
        }
    }

    if (bytes_read == -1) {
        perror("read");
        close(fd);
        return -1;
    }

    close(fd);

    return 0;
}

int main(int argc, char **argv) {
    int i, result;

    if (argc < 2) {
        printf("Usage: %s <file1> [file2] ...\n", argv[0]);
        return 1;
    }

    for (i = 1; i < argc; i++) {
        result = scan_file(argv[i]);
        if (result == 1) {
            printf("%s is infected!\n", argv[i]);
        } else if (result == -1) {
            printf("Error scanning %s\n", argv[i]);
        } else {
            printf("%s is clean.\n", argv[i]);
        }
    }

    return 0;
}