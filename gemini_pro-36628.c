//GEMINI-pro DATASET v1.0 Category: Data recovery tool ; Style: Cyberpunk
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>

struct file_header {
    uint32_t magic;
    uint32_t filesize;
    uint32_t num_files;
};

struct file_entry {
    uint32_t offset;
    uint32_t size;
    char name[256];
};

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <image.img>\n", argv[0]);
        return 1;
    }

    FILE *image = fopen(argv[1], "rb");
    if (!image) {
        perror("fopen");
        return 1;
    }

    // Read the file header
    struct file_header header;
    if (fread(&header, sizeof(header), 1, image) != 1) {
        perror("fread");
        fclose(image);
        return 1;
    }

    // Check the magic number
    if (header.magic != 0x4344524F) {
        fprintf(stderr, "Invalid image format\n");
        fclose(image);
        return 1;
    }

    // Allocate memory for the file entries
    struct file_entry *files = malloc(sizeof(struct file_entry) * header.num_files);
    if (!files) {
        perror("malloc");
        fclose(image);
        return 1;
    }

    // Read the file entries
    if (fread(files, sizeof(struct file_entry), header.num_files, image) != header.num_files) {
        perror("fread");
        fclose(image);
        free(files);
        return 1;
    }

    // Print the file entries
    for (int i = 0; i < header.num_files; i++) {
        printf("%s (%d bytes)\n", files[i].name, files[i].size);
    }

    // Free the memory
    free(files);

    // Close the image
    fclose(image);

    return 0;
}