//GPT-4o-mini DATASET v1.0 Category: Data recovery tool ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <errno.h>

#define SECTOR_SIZE 512
#define BUFFER_SIZE 1024
#define FILE_PATH "recovered_data.dat"

void print_usage(const char *program_name) {
    printf("Usage: %s <disk_image_file> <output_directory>\n", program_name);
}

void recover_data(const char *disk_image, const char *output_directory) {
    int fd = open(disk_image, O_RDONLY);
    if (fd < 0) {
        perror("Error opening disk image file");
        exit(EXIT_FAILURE);
    }

    FILE *output_file = fopen(FILE_PATH, "wb");
    if (!output_file) {
        perror("Error opening output file");
        close(fd);
        exit(EXIT_FAILURE);
    }

    char buffer[BUFFER_SIZE];
    ssize_t bytes_read;

    printf("Recovering data from %s...\n", disk_image);
    
    while ((bytes_read = read(fd, buffer, BUFFER_SIZE)) > 0) {
        fwrite(buffer, 1, bytes_read, output_file);
    }

    if (bytes_read < 0) {
        perror("Error reading disk image");
    }

    printf("Data recovery completed. Data saved to %s\n", FILE_PATH);
    
    fclose(output_file);
    close(fd);
}

void create_recovered_file(const char *directory, const char *file_name) {
    char full_path[BUFFER_SIZE];
    snprintf(full_path, sizeof(full_path), "%s/%s", directory, file_name);

    FILE *file = fopen(full_path, "wb");
    if (!file) {
        perror("Unable to create file in output directory");
        exit(EXIT_FAILURE);
    }

    fprintf(file, "Recovered data from disk. This is a placeholder content.\n");
    fclose(file);
    printf("Placeholder recovered file created at: %s\n", full_path);
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        print_usage(argv[0]);
        return EXIT_FAILURE;
    }

    const char *disk_image_file = argv[1];
    const char *output_directory = argv[2];

    recover_data(disk_image_file, output_directory);
    create_recovered_file(output_directory, "recovered_file.txt");

    return EXIT_SUCCESS;
}