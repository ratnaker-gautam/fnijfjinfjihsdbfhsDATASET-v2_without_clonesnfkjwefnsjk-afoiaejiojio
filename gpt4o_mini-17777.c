//GPT-4o-mini DATASET v1.0 Category: Data recovery tool ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BLOCK_SIZE 512
#define RECOVERY_DIR "recovered_files"

const char *file_signatures[][2] = {
    {"\x89PNG", "png"},
    {"GIF", "gif"},
    {"\xFF\xD8\xFF", "jpg"},
    {"PK\x03\x04", "zip"},
    {NULL, NULL}
};

void create_directory(const char *dir_name) {
    mkdir(dir_name, 0755);
}

int is_signature_valid(const char *buffer, const char *signature) {
    return memcmp(buffer, signature, strlen(signature)) == 0;
}

void recover_file(FILE *disk_image, long offset, const char *file_extension) {
    fseek(disk_image, offset, SEEK_SET);
    char filename[100];
    snprintf(filename, sizeof(filename), "%s/recovered_%ld.%s", RECOVERY_DIR, offset, file_extension);
    
    FILE *recovered_file = fopen(filename, "wb");
    if (recovered_file == NULL) {
        perror("Failed to create recovered file");
        return;
    }
    
    // Write the block to the recovered file
    char buffer[BLOCK_SIZE];
    fread(buffer, BLOCK_SIZE, 1, disk_image);
    fwrite(buffer, BLOCK_SIZE, 1, recovered_file);
    
    fclose(recovered_file);
    printf("Recovered: %s\n", filename);
}

void scan_disk_image(const char *disk_image_path) {
    FILE *disk_image = fopen(disk_image_path, "rb");
    if (disk_image == NULL) {
        perror("Failed to open disk image");
        return;
    }

    char buffer[BLOCK_SIZE];
    create_directory(RECOVERY_DIR);
    
    long offset = 0;
    while (fread(buffer, BLOCK_SIZE, 1, disk_image) == 1) {
        for (int i = 0; file_signatures[i][0] != NULL; i++) {
            if (is_signature_valid(buffer, file_signatures[i][0])) {
                recover_file(disk_image, offset, file_signatures[i][1]);
                break; // Stop checking signatures if one matches
            }
        }
        offset += BLOCK_SIZE;
        fseek(disk_image, offset, SEEK_SET);
    }

    fclose(disk_image);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <disk_image_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    const char *disk_image_path = argv[1];
    scan_disk_image(disk_image_path);
    
    return EXIT_SUCCESS;
}