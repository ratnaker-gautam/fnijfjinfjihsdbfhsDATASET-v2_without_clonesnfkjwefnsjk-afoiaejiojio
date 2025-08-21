//Falcon-180B DATASET v1.0 Category: Data recovery tool ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/stat.h>

#define BUFFER_SIZE 1024

int main(int argc, char **argv) {
    if (argc < 2) {
        printf("Usage: %s <file_path>\n", argv[0]);
        return 1;
    }

    char *file_path = argv[1];
    int fd = open(file_path, O_RDONLY);

    if (fd == -1) {
        printf("Error opening file %s\n", file_path);
        return 1;
    }

    struct stat st;
    if (fstat(fd, &st) == -1) {
        printf("Error getting file status\n");
        close(fd);
        return 1;
    }

    char *buffer = malloc(BUFFER_SIZE);
    if (buffer == NULL) {
        printf("Error allocating memory\n");
        close(fd);
        return 1;
    }

    FILE *output_file = fopen("recovered_data.txt", "w");
    if (output_file == NULL) {
        printf("Error creating output file\n");
        free(buffer);
        close(fd);
        return 1;
    }

    int bytes_read = 0;
    while ((bytes_read = read(fd, buffer, BUFFER_SIZE)) > 0) {
        if (fwrite(buffer, 1, bytes_read, output_file)!= bytes_read) {
            printf("Error writing to output file\n");
            fclose(output_file);
            free(buffer);
            close(fd);
            return 1;
        }
    }

    fclose(output_file);
    free(buffer);
    close(fd);

    printf("Data recovery completed successfully!\n");
    return 0;
}