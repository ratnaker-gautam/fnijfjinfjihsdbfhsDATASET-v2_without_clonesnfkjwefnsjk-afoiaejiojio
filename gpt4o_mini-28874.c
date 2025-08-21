//GPT-4o-mini DATASET v1.0 Category: Data recovery tool ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <sys/stat.h>

#define BUFFER_SIZE 4096
#define DELETED_MARKER "DELETE_ME"

void create_output_directory(const char *path) {
    struct stat st;
    if (stat(path, &st) == -1) {
        if (mkdir(path, 0700) == -1) {
            perror("Error creating output directory");
            exit(EXIT_FAILURE);
        }
    }
}

void recover_file(const char *output_dir, const char *filename, const char *data, size_t data_length) {
    char filepath[512];
    snprintf(filepath, sizeof(filepath), "%s/%s", output_dir, filename);
    
    FILE *recovered_file = fopen(filepath, "wb");
    if (recovered_file == NULL) {
        perror("Error creating recovered file");
        return;
    }

    fwrite(data, 1, data_length, recovered_file);
    fclose(recovered_file);
    printf("Recovered file: %s\n", filepath);
}

void scan_for_deleted_files(const char *input_file, const char *output_dir) {
    FILE *file = fopen(input_file, "rb");
    if (file == NULL) {
        perror("Error opening input file");
        return;
    }

    fseek(file, 0, SEEK_END);
    long file_size = ftell(file);
    fseek(file, 0, SEEK_SET);

    char buffer[BUFFER_SIZE];
    size_t bytes_read;
    size_t current_position = 0;

    while ((bytes_read = fread(buffer, 1, BUFFER_SIZE, file)) > 0) {
        for (size_t i = 0; i < bytes_read; i++) {
            if (memcmp(&buffer[i], DELETED_MARKER, strlen(DELETED_MARKER)) == 0) {
                // Found a deleted marker
                size_t data_length = bytes_read - i - strlen(DELETED_MARKER);
                char output_filename[64];
                snprintf(output_filename, sizeof(output_filename), "recovered_file_%lu.bin", current_position++);
                
                // Recover the file
                recover_file(output_dir, output_filename, &buffer[i + strlen(DELETED_MARKER)], data_length);
            }
        }
        current_position += bytes_read / BUFFER_SIZE;
    }

    fclose(file);
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <input_file> <output_directory>\n", argv[0]);
        return EXIT_FAILURE;
    }

    const char *input_file = argv[1];
    const char *output_dir = argv[2];

    // Create the output directory if it doesn't exist
    create_output_directory(output_dir);

    // Scan for deleted files in the input file
    scan_for_deleted_files(input_file, output_dir);

    printf("Data recovery process completed.\n");
    return EXIT_SUCCESS;
}