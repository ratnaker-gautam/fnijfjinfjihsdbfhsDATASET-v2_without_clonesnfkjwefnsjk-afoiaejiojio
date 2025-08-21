//MISTRAL-7B DATASET v1.0 Category: Image to ASCII art converter ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>

#define WIDTH 30
#define HEIGHT 10
#define BORDER '*'
#define EMPTY ' '
#define MIN_CHAR 'a'
#define MAX_CHAR 'z'

void die(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

void check_image_file(const char *filename) {
    int fd;
    struct stat st;

    if ((fd = open(filename, O_RDONLY)) == -1) {
        die("Failed to open image file.\n");
    }

    if (fstat(fd, &st) == -1) {
        die("Failed to get image file status.\n");
    }

    if (st.st_size != WIDTH * HEIGHT) {
        die("Image file has incorrect size.\n");
    }

    close(fd);
}

void check_ascii_file(const char *filename) {
    int fd;

    if ((fd = open(filename, O_WRONLY | O_CREAT | O_TRUNC, 0644)) == -1) {
        die("Failed to open or create ascii file.\n");
    }

    close(fd);
}

void check_args(int argc, char **argv) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s image input output\n", argv[0]);
        exit(EXIT_FAILURE);
    }
}

int main(int argc, char **argv) {
    check_args(argc, argv);

    const char *image_filename = argv[1];
    const char *ascii_filename = argv[2];

    check_image_file(image_filename);
    check_ascii_file(ascii_filename);

    int fd_image, fd_ascii;
    unsigned char image_buffer[WIDTH * HEIGHT];
    char ascii_buffer[WIDTH * HEIGHT];

    if ((fd_image = open(image_filename, O_RDONLY)) == -1) {
        die("Failed to open image file.\n");
    }

    if (read(fd_image, image_buffer, WIDTH * HEIGHT) != WIDTH * HEIGHT) {
        die("Failed to read image data.\n");
    }

    close(fd_image);

    int x, y;
    for (y = 0; y < HEIGHT; ++y) {
        for (x = 0; x < WIDTH; ++x) {
            unsigned char pixel = image_buffer[y * WIDTH + x];
            char ascii_char = BORDER;

            if (pixel == EMPTY) {
                ascii_char = EMPTY;
            } else {
                ascii_char = MIN_CHAR + (pixel % (MAX_CHAR - MIN_CHAR + 1));
            }

            ascii_buffer[y * WIDTH + x] = ascii_char;
        }
    }

    if ((fd_ascii = open(ascii_filename, O_WRONLY)) == -1) {
        die("Failed to open or create ascii file.\n");
    }

    if (write(fd_ascii, ascii_buffer, WIDTH * HEIGHT) != WIDTH * HEIGHT) {
        die("Failed to write ascii data.\n");
    }

    close(fd_ascii);

    printf("Image to ascii art conversion successful!\n");
    return EXIT_SUCCESS;
}