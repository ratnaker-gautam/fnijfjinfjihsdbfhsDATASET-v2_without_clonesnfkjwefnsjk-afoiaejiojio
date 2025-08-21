//GEMINI-pro DATASET v1.0 Category: Data recovery tool ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <errno.h>

// Constants
#define SECTOR_SIZE 512
#define FAT_ENTRY_SIZE 32
#define MAX_FILENAME_SIZE 255

// Structures
typedef struct {
    unsigned int start_sector;
    unsigned int size_in_sectors;
} FileRecord;

// Functions
int read_sector(int fd, unsigned int sector, void *buffer);
int write_sector(int fd, unsigned int sector, const void *buffer);
int find_file(int fd, const char *filename, FileRecord *file_record);
int recover_file(int fd, const FileRecord *file_record, const char *output_file);
int main(int argc, char *argv[]) {
    if (argc != 4) {
        fprintf(stderr, "Usage: %s <disk image> <filename> <output file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    // Open the disk image
    int fd = open(argv[1], O_RDWR);
    if (fd == -1) {
        perror("open");
        return EXIT_FAILURE;
    }

    // Find the file record
    FileRecord file_record;
    if (find_file(fd, argv[2], &file_record) != 0) {
        fprintf(stderr, "File not found\n");
        close(fd);
        return EXIT_FAILURE;
    }

    // Recover the file
    if (recover_file(fd, &file_record, argv[3]) != 0) {
        fprintf(stderr, "Error recovering file\n");
        close(fd);
        return EXIT_FAILURE;
    }

    // Close the disk image
    close(fd);

    return EXIT_SUCCESS;
}

int read_sector(int fd, unsigned int sector, void *buffer) {
    if (lseek(fd, sector * SECTOR_SIZE, SEEK_SET) == -1) {
        perror("lseek");
        return -1;
    }

    if (read(fd, buffer, SECTOR_SIZE) != SECTOR_SIZE) {
        perror("read");
        return -1;
    }

    return 0;
}

int write_sector(int fd, unsigned int sector, const void *buffer) {
    if (lseek(fd, sector * SECTOR_SIZE, SEEK_SET) == -1) {
        perror("lseek");
        return -1;
    }

    if (write(fd, buffer, SECTOR_SIZE) != SECTOR_SIZE) {
        perror("write");
        return -1;
    }

    return 0;
}

int find_file(int fd, const char *filename, FileRecord *file_record) {
    // Read the FAT
    unsigned char fat[SECTOR_SIZE * 9];
    if (read_sector(fd, 1, fat) != 0) {
        return -1;
    }

    // Find the file's first FAT entry
    unsigned int fat_entry = 2;
    while (fat_entry < SECTOR_SIZE * 9 && fat[fat_entry] != 0xFF) {
        // Check if the file's name matches the given filename
        char filename_buffer[MAX_FILENAME_SIZE + 1];
        if (read_sector(fd, fat_entry + (SECTOR_SIZE - FAT_ENTRY_SIZE) / 2, filename_buffer) != 0) {
            return -1;
        }

        if (strcmp(filename, filename_buffer) == 0) {
            // Get the file's start sector and size
            file_record->start_sector = fat[fat_entry] | (fat[fat_entry + 1] << 8);
            file_record->size_in_sectors = fat[fat_entry + 2] | (fat[fat_entry + 3] << 8);

            return 0;
        }

        // Move to the next FAT entry
        fat_entry += FAT_ENTRY_SIZE;
    }

    return -1;
}

int recover_file(int fd, const FileRecord *file_record, const char *output_file) {
    // Open the output file
    FILE *output = fopen(output_file, "wb");
    if (output == NULL) {
        perror("fopen");
        return -1;
    }

    // Read the file's sectors and write them to the output file
    unsigned char sector_buffer[SECTOR_SIZE];
    for (unsigned int sector = file_record->start_sector; sector < file_record->start_sector + file_record->size_in_sectors; sector++) {
        if (read_sector(fd, sector, sector_buffer) != 0) {
            fclose(output);
            return -1;
        }

        if (fwrite(sector_buffer, SECTOR_SIZE, 1, output) != 1) {
            fclose(output);
            return -1;
        }
    }

    // Close the output file
    fclose(output);

    return 0;
}