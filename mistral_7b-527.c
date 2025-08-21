//MISTRAL-7B DATASET v1.0 Category: Image Editor ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <fcntl.h>
#include <sys/mman.h>

#define MAX_WIDTH 80
#define MAX_HEIGHT 80

struct pgm_header {
    char magic_number[2];
    int image_width;
    int image_height;
    short max_value;
};

typedef struct pgm_header pgm_header;

void die(const char *msg) {
    perror(msg);
    exit(1);
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s input.pgm output.pgm\n", argv[0]);
        exit(1);
    }

    char *input_file = argv[1];
    char *output_file = argv[2];

    int fd_input = open(input_file, O_RDONLY);
    if (fd_input == -1) die("Error opening input file");

    pgm_header header;
    if (read(fd_input, &header, sizeof(header)) != sizeof(header))
        die("Error reading header from input file");

    int width = header.image_width;
    int height = header.image_height;

    if (width > MAX_WIDTH || height > MAX_HEIGHT) {
        fprintf(stderr, "Image size too large\n");
        exit(1);
    }

    int bytes_per_line = (width + 7) / 8;

    int fd_output = open(output_file, O_WRONLY | O_CREAT | O_TRUNC, S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH);
    if (fd_output == -1) die("Error opening output file");

    char *image_data = mmap(NULL, bytes_per_line * height, PROT_READ | PROT_WRITE, MAP_PRIVATE, fd_input, 0);
    if (image_data == MAP_FAILED) die("Error mapping input file to memory");

    int x, y;
    for (y = 0; y < height; ++y) {
        for (x = 0; x < width; ++x) {
            int pixel_offset = y * bytes_per_line + (x + 7) / 8;
            unsigned char new_value = getchar();
            if (new_value < 0 || new_value > header.max_value) {
                fprintf(stderr, "Invalid pixel value\n");
                exit(1);
            }
            image_data[pixel_offset] = new_value;
        }
    }

    header.max_value = 255;
    write(fd_output, &header, sizeof(header));
    write(fd_output, image_data, bytes_per_line * height);

    munmap(image_data, bytes_per_line * height);
    close(fd_input);
    close(fd_output);

    return 0;
}