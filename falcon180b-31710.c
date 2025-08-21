//Falcon-180B DATASET v1.0 Category: Data recovery tool ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>

#define BUFFER_SIZE 1024

void read_file(int fd, char *filename) {
    char buffer[BUFFER_SIZE];
    int bytes_read;
    FILE *output_file;

    output_file = fopen(filename, "wb");
    if (output_file == NULL) {
        printf("Error: Could not open output file.\n");
        exit(1);
    }

    while ((bytes_read = read(fd, buffer, BUFFER_SIZE))!= 0) {
        fwrite(buffer, 1, bytes_read, output_file);
    }

    fclose(output_file);
}

int main(int argc, char *argv[]) {
    if (argc!= 3) {
        printf("Usage: %s <input_file> <output_file>\n", argv[0]);
        return 1;
    }

    int input_fd, output_fd;
    char *input_filename = argv[1];
    char *output_filename = argv[2];

    input_fd = open(input_filename, O_RDONLY);
    if (input_fd == -1) {
        printf("Error: Could not open input file.\n");
        return 1;
    }

    output_fd = open(output_filename, O_WRONLY | O_CREAT, 0644);
    if (output_fd == -1) {
        printf("Error: Could not create output file.\n");
        close(input_fd);
        return 1;
    }

    read_file(input_fd, output_filename);

    close(input_fd);
    close(output_fd);

    printf("Data recovery successful!\n");
    return 0;
}