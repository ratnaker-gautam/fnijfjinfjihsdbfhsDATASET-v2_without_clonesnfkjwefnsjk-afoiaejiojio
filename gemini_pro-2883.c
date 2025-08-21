//GEMINI-pro DATASET v1.0 Category: System boot optimizer ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define BOOT_SECTOR_SIZE 512
#define SECTORS_PER_CLUSTER 8
#define CLUSTERS_PER_FAT1 9
#define CLUSTERS_PER_FAT2 6
#define CLUSTERS_PER_ROOT 14
#define TOTAL_SECTORS 512
#define FAT_SIZE_SECTORS 2
#define ROOT_DIR_SIZE_SECTORS (8 * SECTORS_PER_CLUSTER)

typedef struct {
    char name[11];
    char attributes;
    unsigned short create_time;
    unsigned short create_date;
    unsigned short last_access_date;
    unsigned short last_modified_time;
    unsigned short last_modified_date;
    unsigned short first_cluster_low;
    unsigned short first_cluster_high;
    unsigned short file_size;
} FatDirectoryEntry;

typedef struct {
    char jump_instruction[3];
    char oem[8];
    unsigned short sector_size;
    unsigned char sectors_per_cluster;
    unsigned short reserved_sector_count;
    unsigned char number_of_fats;
    unsigned short max_root_dir_entries;
    unsigned short total_sectors;
    unsigned short media_type;
    unsigned short sectors_per_fat;
    unsigned short sectors_per_track;
    unsigned short number_of_heads;
    unsigned short hidden_sectors;
    unsigned int large_sector_count;
} FatBootSector;

int main() {
    // Read the boot sector
    FILE *boot_sector_file = fopen("boot_sector.bin", "rb");
    if (boot_sector_file == NULL) {
        printf("Error opening the boot sector file!\n");
        return -1;
    }
    FatBootSector boot_sector;
    fread(&boot_sector, sizeof(FatBootSector), 1, boot_sector_file);
    fclose(boot_sector_file);

    // Calculate the offset of the root directory
    unsigned int root_dir_offset = boot_sector.reserved_sector_count + boot_sector.number_of_fats * boot_sector.sectors_per_fat;

    // Read the root directory
    FILE *root_dir_file = fopen("root_dir.bin", "rb");
    if (root_dir_file == NULL) {
        printf("Error opening the root directory file!\n");
        return -1;
    }
    fseek(root_dir_file, root_dir_offset * boot_sector.sector_size, SEEK_SET);
    FatDirectoryEntry root_dir_entries[boot_sector.max_root_dir_entries];
    fread(root_dir_entries, sizeof(FatDirectoryEntry), boot_sector.max_root_dir_entries, root_dir_file);
    fclose(root_dir_file);

    // Print the root directory entries
    printf("Root directory entries:\n");
    for (int i = 0; i < boot_sector.max_root_dir_entries; i++) {
        if (root_dir_entries[i].name[0] != 0) {
            printf("  %s\n", root_dir_entries[i].name);
        }
    }

    return 0;
}