//Falcon-180B DATASET v1.0 Category: Data recovery tool ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <errno.h>

#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
    if (argc!= 3) {
        printf("Usage: %s <file_path> <output_file>\n", argv[0]);
        exit(1);
    }

    char *file_path = argv[1];
    char *output_file = argv[2];

    int fd = open(file_path, O_RDONLY);
    if (fd == -1) {
        printf("Error: Failed to open file '%s'.\n", file_path);
        exit(1);
    }

    struct stat stat_buf;
    if (fstat(fd, &stat_buf) == -1) {
        printf("Error: Failed to get file size.\n");
        close(fd);
        exit(1);
    }

    int file_size = stat_buf.st_size;
    char *file_data = malloc(file_size);
    if (file_data == NULL) {
        printf("Error: Failed to allocate memory.\n");
        close(fd);
        exit(1);
    }

    ssize_t bytes_read = 0;
    while (bytes_read < file_size) {
        ssize_t num_bytes = read(fd, file_data + bytes_read, file_size - bytes_read);
        if (num_bytes == -1) {
            printf("Error: Failed to read file.\n");
            free(file_data);
            close(fd);
            exit(1);
        }
        bytes_read += num_bytes;
    }

    close(fd);

    FILE *output_file_ptr = fopen(output_file, "wb");
    if (output_file_ptr == NULL) {
        printf("Error: Failed to open output file.\n");
        free(file_data);
        exit(1);
    }

    fwrite(file_data, file_size, 1, output_file_ptr);
    fclose(output_file_ptr);

    free(file_data);

    printf("File recovery successful.\n");

    return 0;
}