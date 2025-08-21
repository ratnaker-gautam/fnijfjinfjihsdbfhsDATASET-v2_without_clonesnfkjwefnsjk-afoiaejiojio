//GEMINI-pro DATASET v1.0 Category: Data recovery tool ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <dirent.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>

#define BUF_SIZE 4096

typedef struct {
    char *name;
    uint64_t size;
    uint64_t offset;
} file_t;

file_t *files;
int num_files;

int main(int argc, char **argv) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <disk image>\n", argv[0]);
        return 1;
    }

    // Open the disk image
    int fd = open(argv[1], O_RDONLY);
    if (fd == -1) {
        perror("open");
        return 1;
    }

    // Read the MBR
    char mbr[512];
    if (read(fd, mbr, sizeof(mbr)) != sizeof(mbr)) {
        perror("read");
        return 1;
    }

    // Check for the MBR signature
    if (memcmp(mbr + 510, "\x55\xaa", 2) != 0) {
        fprintf(stderr, "Invalid MBR signature\n");
        return 1;
    }

    // Get the number of partitions
    uint8_t num_partitions = mbr[0x1be];

    // Read the partition table
    struct partition_entry {
        uint8_t status;
        uint8_t chs[3];
        uint8_t type;
        uint32_t lba_start;
        uint32_t num_sectors;
    } __attribute__((packed)) partitions[4];
    memcpy(partitions, mbr + 0x1be + 1, sizeof(partitions));

    // Find the FAT partition
    int fat_partition = -1;
    for (int i = 0; i < num_partitions; i++) {
        if (partitions[i].type == 0xc) {
            fat_partition = i;
            break;
        }
    }

    // Check if we found the FAT partition
    if (fat_partition == -1) {
        fprintf(stderr, "No FAT partition found\n");
        return 1;
    }

    // Get the LBA start and number of sectors of the FAT partition
    uint32_t fat_lba_start = partitions[fat_partition].lba_start;
    uint32_t fat_num_sectors = partitions[fat_partition].num_sectors;

    // Read the FAT
    uint8_t *fat = malloc(fat_num_sectors * 512);
    if (fat == NULL) {
        perror("malloc");
        return 1;
    }
    if (pread(fd, fat, fat_num_sectors * 512, fat_lba_start * 512) != fat_num_sectors * 512) {
        perror("pread");
        return 1;
    }

    // Find the root directory
    uint32_t root_dir_lba = fat[0] | (fat[1] << 8) | (fat[2] << 16) | (fat[3] << 24);

    // Read the root directory
    uint8_t *root_dir = malloc(512);
    if (root_dir == NULL) {
        perror("malloc");
        return 1;
    }
    if (pread(fd, root_dir, 512, root_dir_lba * 512) != 512) {
        perror("pread");
        return 1;
    }

    // Find all the files in the root directory
    num_files = 0;
    for (int i = 0; i < 512; i += 32) {
        if (root_dir[i] == 0xe5) {
            // Deleted file
            continue;
        }

        if (root_dir[i] == 0x00) {
            // End of directory
            break;
        }

        char name[12];
        memcpy(name, root_dir + i + 1, 11);
        name[11] = '\0';

        uint32_t size = root_dir[i + 28] | (root_dir[i + 29] << 8) | (root_dir[i + 30] << 16) | (root_dir[i + 31] << 24);

        uint32_t lba_start = root_dir[i + 20] | (root_dir[i + 21] << 8) | (root_dir[i + 26] << 16) | (root_dir[i + 27] << 24);

        files = realloc(files, (num_files + 1) * sizeof(file_t));
        files[num_files].name = strdup(name);
        files[num_files].size = size;
        files[num_files].offset = lba_start;
        num_files++;
    }

    // Print the files
    for (int i = 0; i < num_files; i++) {
        printf("%s %llu %llu\n", files[i].name, files[i].size, files[i].offset);
    }

    // Free the memory
    for (int i = 0; i < num_files; i++) {
        free(files[i].name);
    }
    free(files);
    free(fat);
    free(root_dir);

    // Close the disk image
    close(fd);

    return 0;
}