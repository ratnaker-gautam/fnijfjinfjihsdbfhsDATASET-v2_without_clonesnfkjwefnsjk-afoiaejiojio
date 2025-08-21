//GEMINI-pro DATASET v1.0 Category: Data recovery tool ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

typedef struct {
    uint32_t offset;
    uint32_t size;
    char name[64];
} FileHeader;

int recover_data(char *disk_image, char *recovered_dir) {
    FILE *disk_fp, *recovered_fp;
    FileHeader header;

    // Open the disk image for reading
    disk_fp = fopen(disk_image, "rb");
    if (!disk_fp) {
        printf("Could not open disk image '%s'.\n", disk_image);
        return -1;
    }

    // Create the directory for recovered files
    if (mkdir(recovered_dir) != 0) {
        printf("Could not create recovered directory '%s'.\n", recovered_dir);
        fclose(disk_fp);
        return -1;
    }

    // Read the file header from the disk image
    fread(&header, sizeof(FileHeader), 1, disk_fp);

    // Iterate through the file headers
    while (header.size != 0) {
        // Open the recovered file for writing
        recovered_fp = fopen(header.name, "wb");
        if (!recovered_fp) {
            printf("Could not open recovered file '%s'.\n", header.name);
            fclose(disk_fp);
            return -1;
        }

        // Seek to the offset of the file in the disk image
        fseek(disk_fp, header.offset, SEEK_SET);

        // Write the file data to the recovered file
        fwrite(header.name, header.size, 1, recovered_fp);
        printf("Recovering file '%s'...\n", header.name);

        // Close the recovered file
        fclose(recovered_fp);

        // Read the next file header from the disk image
        fread(&header, sizeof(FileHeader), 1, disk_fp);
    }

    // Close the disk image
    fclose(disk_fp);

    return 0;
}

int main() {
    // Paths to the disk image and recovered directory
    char disk_image[] = "lost_data.img";
    char recovered_dir[] = "recovered_files";

    // Execute the data recovery operation
    int status = recover_data(disk_image, recovered_dir);

    if (status == 0) {
        printf("Data recovery complete. Check the '%s' directory for recovered files.\n", recovered_dir);
    } else {
        printf("Data recovery failed.\n");
    }

    return 0;
}