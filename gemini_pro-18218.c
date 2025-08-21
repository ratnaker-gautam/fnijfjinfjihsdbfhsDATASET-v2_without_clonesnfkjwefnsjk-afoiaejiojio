//GEMINI-pro DATASET v1.0 Category: Data recovery tool ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SECTOR_SIZE 512
#define DISK_SIZE (1024 * 1024 * 1024)

// Structure to store sector data
typedef struct {
    unsigned char data[SECTOR_SIZE];
} Sector;

// Structure to store disk data
typedef struct {
    Sector *sectors;
    unsigned int num_sectors;
} Disk;

// Function to read a sector from disk
int read_sector(Disk *disk, unsigned int sector_num, Sector *sector) {
    if (sector_num >= disk->num_sectors) {
        return -1;
    }

    memcpy(sector->data, &disk->sectors[sector_num], SECTOR_SIZE);

    return 0;
}

// Function to write a sector to disk
int write_sector(Disk *disk, unsigned int sector_num, Sector *sector) {
    if (sector_num >= disk->num_sectors) {
        return -1;
    }

    memcpy(&disk->sectors[sector_num], sector->data, SECTOR_SIZE);

    return 0;
}

// Function to open a disk file
int open_disk(const char *filename, Disk **disk) {
    FILE *fp = fopen(filename, "rb+");
    if (fp == NULL) {
        return -1;
    }

    // Allocate memory for disk data
    *disk = malloc(sizeof(Disk));
    if (*disk == NULL) {
        fclose(fp);
        return -1;
    }

    // Read disk size from file
    fseek(fp, 0, SEEK_END);
    (*disk)->num_sectors = ftell(fp) / SECTOR_SIZE;

    // Allocate memory for sectors
    (*disk)->sectors = malloc((*disk)->num_sectors * sizeof(Sector));
    if ((*disk)->sectors == NULL) {
        free(*disk);
        fclose(fp);
        return -1;
    }

    // Read sectors from file
    fseek(fp, 0, SEEK_SET);
    for (unsigned int i = 0; i < (*disk)->num_sectors; i++) {
        fread((*disk)->sectors[i].data, SECTOR_SIZE, 1, fp);
    }

    fclose(fp);

    return 0;
}

// Function to close a disk file
int close_disk(Disk *disk) {
    free(disk->sectors);
    free(disk);

    return 0;
}

// Function to scan a disk for lost files
int scan_disk(Disk *disk, const char *filename) {
    // Buffer to store sector data
    Sector sector;

    // Loop through all sectors on disk
    for (unsigned int i = 0; i < disk->num_sectors; i++) {
        // Read sector from disk
        if (read_sector(disk, i, &sector) != 0) {
            return -1;
        }

        // Search sector for filename
        if (strstr((char *)sector.data, filename) != NULL) {
            printf("Found file %s in sector %u\n", filename, i);

            // Recover file from sector
            FILE *fp = fopen(filename, "wb");
            if (fp == NULL) {
                return -1;
            }

            fwrite(sector.data, SECTOR_SIZE, 1, fp);
            fclose(fp);
        }
    }

    return 0;
}

int main(int argc, char **argv) {
    if (argc != 3) {
        printf("Usage: %s <disk file> <filename>\n", argv[0]);
        return -1;
    }

    // Open disk file
    Disk *disk;
    if (open_disk(argv[1], &disk) != 0) {
        printf("Error opening disk file\n");
        return -1;
    }

    // Scan disk for lost files
    if (scan_disk(disk, argv[2]) != 0) {
        printf("Error scanning disk\n");
        close_disk(disk);
        return -1;
    }

    // Close disk file
    close_disk(disk);

    return 0;
}