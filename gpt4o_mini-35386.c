//GPT-4o-mini DATASET v1.0 Category: Data recovery tool ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUFFER_SIZE 1024
#define FILE_SIGNATURES_COUNT 3

// Structure to hold file type and its signature
typedef struct {
    const char *extension;
    const unsigned char *signature;
    size_t sig_length;
} FileSignature;

// Define common file signatures
const FileSignature signatures[FILE_SIGNATURES_COUNT] = {
    { "jpg", (unsigned char[]){0xFF, 0xD8, 0xFF}, 3 },
    { "png", (unsigned char[]){0x89, 0x50, 0x4E, 0x47}, 4 },
    { "pdf", (unsigned char[]){0x25, 0x50, 0x44, 0x46}, 4 }
};

// Function to check if a memory buffer starts with a given signature
int starts_with_signature(const unsigned char *buffer, const unsigned char *signature, size_t sig_length) {
    return memcmp(buffer, signature, sig_length) == 0;
}

// Function to recover files from a disk image
void recover_files(const char *disk_image) {
    FILE *file = fopen(disk_image, "rb");
    if (!file) {
        perror("Failed to open disk image");
        return;
    }

    unsigned char buffer[BUFFER_SIZE];
    size_t bytesRead;
    int file_count = 0;

    // Read the disk image buffer
    while ((bytesRead = fread(buffer, 1, BUFFER_SIZE, file)) > 0) {
        // Check for known file signatures
        for (int i = 0; i < FILE_SIGNATURES_COUNT; ++i) {
            const FileSignature *sig = &signatures[i];
            if (bytesRead >= sig->sig_length && starts_with_signature(buffer, sig->signature, sig->sig_length)) {
                // Generate a filename
                char filename[64];
                sprintf(filename, "recovered_file_%03d.%s", file_count++, sig->extension);

                // Write the recovered file
                FILE *output = fopen(filename, "wb");
                if (output) {
                    fwrite(buffer, 1, bytesRead, output);
                    fclose(output);
                    printf("Recovered: %s\n", filename);
                } else {
                    perror("Failed to create recovery file");
                }
                break; // Exit the loop on first match
            }
        }
    }

    fclose(file);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <disk_image_path>\n", argv[0]);
        return EXIT_FAILURE;
    }

    recover_files(argv[1]);
    return EXIT_SUCCESS;
}