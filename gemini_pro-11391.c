//GEMINI-pro DATASET v1.0 Category: Data recovery tool ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SECTOR_SIZE 512
#define MAX_SECTORS 100000

typedef struct {
    char name[12];
    int size;
    int first_sector;
} file_entry;

typedef struct {
    file_entry files[MAX_SECTORS];
    int num_files;
} directory;

int main() {
    // Open the disk image file
    FILE *disk_image = fopen("disk.img", "rb");
    if (disk_image == NULL) {
        perror("Error opening disk image file");
        return EXIT_FAILURE;
    }

    // Read the directory sector
    unsigned char directory_sector[SECTOR_SIZE];
    fseek(disk_image, 0, SEEK_SET);
    fread(directory_sector, SECTOR_SIZE, 1, disk_image);

    // Parse the directory sector
    directory dir;
    dir.num_files = directory_sector[0];
    for (int i = 0; i < dir.num_files; i++) {
        memcpy(dir.files[i].name, directory_sector + 1 + i * sizeof(file_entry), 12);
        dir.files[i].size = *(int *)(directory_sector + 1 + i * sizeof(file_entry) + 12);
        dir.files[i].first_sector = *(int *)(directory_sector + 1 + i * sizeof(file_entry) + 16);
    }

    // Create a file for each file in the directory
    for (int i = 0; i < dir.num_files; i++) {
        FILE *file = fopen(dir.files[i].name, "wb");
        if (file == NULL) {
            perror("Error opening file");
            continue;
        }

        // Read the file sectors
        unsigned char file_sectors[SECTOR_SIZE * dir.files[i].size];
        fseek(disk_image, dir.files[i].first_sector * SECTOR_SIZE, SEEK_SET);
        fread(file_sectors, SECTOR_SIZE * dir.files[i].size, 1, disk_image);

        // Write the file sectors to the file
        fwrite(file_sectors, SECTOR_SIZE * dir.files[i].size, 1, file);

        // Close the file
        fclose(file);
    }

    // Close the disk image file
    fclose(disk_image);

    return EXIT_SUCCESS;
}