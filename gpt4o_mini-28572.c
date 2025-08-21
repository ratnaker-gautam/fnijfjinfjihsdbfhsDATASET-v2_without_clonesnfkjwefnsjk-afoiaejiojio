//GPT-4o-mini DATASET v1.0 Category: Data recovery tool ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>

#define BLOCK_SIZE 4096
#define SIGNATURE_SIZE 4
#define OUTPUT_FILE "recovered_files.txt"

// Define some common file signatures
const char *file_signatures[][2] = {
    {"JPEG", "\xFF\xD8\xFF"},
    {"PNG", "\x89\x50\x4E\x47"},
    {"GIF", "\x47\x49\x46\x38"},
    {"PDF", "%PDF"},
    {"ZIP", "\x50\x4B\x03\x04"},
    {NULL, NULL} // Sentinel for the array
};

// Helper function to check if a signature matches
int check_signature(const unsigned char *buffer, const char *signature) {
    return memcmp(buffer, signature, SIGNATURE_SIZE) == 0;
}

// Function to recover files from the specified partition
void recover_files(const char *partition_path) {
    int fd = open(partition_path, O_RDONLY);
    if (fd < 0) {
        perror("Unable to open partition");
        return;
    }

    unsigned char *buffer = malloc(BLOCK_SIZE);
    if (!buffer) {
        perror("Memory allocation failed");
        close(fd);
        return;
    }

    FILE *output_file = fopen(OUTPUT_FILE, "w");
    if (!output_file) {
        perror("Unable to open output file");
        free(buffer);
        close(fd);
        return;
    }

    ssize_t bytes_read;
    int block_number = 0;
    while ((bytes_read = read(fd, buffer, BLOCK_SIZE)) > 0) {
        for (int i = 0; ; i++) {
            if (file_signatures[i][0] == NULL) break; // End of signatures

            if (check_signature(buffer, file_signatures[i][1])) {
                fprintf(output_file, "Found %s in block %d\n", file_signatures[i][0], block_number);
                printf("Found %s in block %d\n", file_signatures[i][0], block_number);
            }
        }
        block_number++;
    }

    if (bytes_read < 0) {
        perror("Error reading partition");
    }

    fclose(output_file);
    free(buffer);
    close(fd);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <partition_path>\n", argv[0]);
        return EXIT_FAILURE;
    }

    recover_files(argv[1]);
    return EXIT_SUCCESS;
}