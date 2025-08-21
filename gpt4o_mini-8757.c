//GPT-4o-mini DATASET v1.0 Category: Data recovery tool ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BLOCK_SIZE 512
#define MAX_FILES 100
#define SIGNATURE_SIZE 4

typedef struct {
    char name[256];
    long offset;
} FoundFile;

const char *JPEG_SIGNATURE = "\xFF\xD8\xFF";
const char *PNG_SIGNATURE = "\x89\x50\x4E\x47";

FoundFile found_files[MAX_FILES];
int file_count = 0;

void print_usage() {
    printf("Data Recovery Tool\n");
    printf("Usage: ./data_recovery_tool <disk_image>\n");
}

int check_signature(const char *buffer, const char *signature, size_t sig_size) {
    return memcmp(buffer, signature, sig_size) == 0;
}

void scan_disk_image(const char *file_path) {
    FILE *image_file = fopen(file_path, "rb");
    if (!image_file) {
        perror("Error opening disk image");
        exit(EXIT_FAILURE);
    }

    char buffer[BLOCK_SIZE];
    long offset = 0;

    while (fread(buffer, sizeof(char), BLOCK_SIZE, image_file) == BLOCK_SIZE) {
        if (file_count >= MAX_FILES) {
            break;
        }
        
        if (check_signature(buffer, JPEG_SIGNATURE, 3)) {
            snprintf(found_files[file_count].name, sizeof(found_files[file_count].name), "Image_%d.jpg", file_count + 1);
            found_files[file_count].offset = offset;
            file_count++;
        } else if (check_signature(buffer, PNG_SIGNATURE, SIGNATURE_SIZE)) {
            snprintf(found_files[file_count].name, sizeof(found_files[file_count].name), "Image_%d.png", file_count + 1);
            found_files[file_count].offset = offset;
            file_count++;
        }

        offset += BLOCK_SIZE;
    }

    fclose(image_file);
}

void restore_files(const char *file_path) {
    FILE *image_file = fopen(file_path, "rb");
    if (!image_file) {
        perror("Error opening disk image");
        exit(EXIT_FAILURE);
    }

    for (int i = 0; i < file_count; i++) {
        char output_filename[260];
        snprintf(output_filename, sizeof(output_filename), "%s", found_files[i].name);
        
        FILE *output_file = fopen(output_filename, "wb");
        if (!output_file) {
            perror("Error creating output file");
            continue;
        }

        fseek(image_file, found_files[i].offset, SEEK_SET);
        
        char buffer[BLOCK_SIZE];
        while (fread(buffer, sizeof(char), BLOCK_SIZE, image_file) == BLOCK_SIZE) {
            // Check for end of JPEG (FF D9) or PNG (IEND) marker to stop reading.
            if (check_signature(buffer, "\xFF\xD9", 2) || check_signature(buffer, "\x00\x00\x00\x00IEND", 8)) {
                fwrite(buffer, sizeof(char), BLOCK_SIZE, output_file);
                break;
            }
            fwrite(buffer, sizeof(char), BLOCK_SIZE, output_file);
        }

        fclose(output_file);
    }

    fclose(image_file);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        print_usage();
        return EXIT_FAILURE;
    }

    scan_disk_image(argv[1]);

    printf("Found %d files:\n", file_count);
    for (int i = 0; i < file_count; i++) {
        printf("Restore: %s (Offset: %ld)\n", found_files[i].name, found_files[i].offset);
    }
    
    restore_files(argv[1]);

    printf("Restoration process completed.\n");

    return EXIT_SUCCESS;
}