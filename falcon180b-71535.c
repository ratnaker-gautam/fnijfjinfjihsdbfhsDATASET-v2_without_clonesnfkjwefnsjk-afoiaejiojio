//Falcon-180B DATASET v1.0 Category: Data recovery tool ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <errno.h>

#define BUFFER_SIZE 1024

int main(int argc, char **argv) {
    if (argc!= 3) {
        printf("Usage: %s <device> <output_file>\n", argv[0]);
        exit(1);
    }

    int device_fd = open(argv[1], O_RDONLY);
    if (device_fd == -1) {
        perror("open");
        exit(1);
    }

    struct stat device_stat;
    if (fstat(device_fd, &device_stat) == -1) {
        perror("fstat");
        exit(1);
    }

    FILE *output_file = fopen(argv[2], "w");
    if (output_file == NULL) {
        perror("fopen");
        exit(1);
    }

    char buffer[BUFFER_SIZE];
    while (1) {
        int bytes_read = read(device_fd, buffer, BUFFER_SIZE);
        if (bytes_read == -1) {
            if (errno == EINTR) {
                continue;
            } else if (errno == EIO) {
                printf("Error: Input/output error\n");
                exit(1);
            } else {
                perror("read");
                exit(1);
            }
        } else if (bytes_read == 0) {
            break;
        }

        fwrite(buffer, 1, bytes_read, output_file);
    }

    fclose(output_file);
    close(device_fd);

    printf("Data recovery completed.\n");
    return 0;
}