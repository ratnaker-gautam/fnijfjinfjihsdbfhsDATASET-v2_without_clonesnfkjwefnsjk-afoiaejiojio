//GEMINI-pro DATASET v1.0 Category: Data recovery tool ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

#define SECTOR_SIZE 512
#define FAT_ENTRIES 256

typedef struct {
  unsigned char boot_sector[SECTOR_SIZE];
  unsigned char fat[SECTOR_SIZE * FAT_ENTRIES];
  unsigned char root_directory[SECTOR_SIZE * 16];
  unsigned char data_sectors[SECTOR_SIZE * 1024];
} floppy_disk;

int main(int argc, char **argv) {
  if (argc < 2) {
    fprintf(stderr, "Usage: %s <floppy disk image>\n", argv[0]);
    return EXIT_FAILURE;
  }

  FILE *disk_image = fopen(argv[1], "rb");
  if (disk_image == NULL) {
    fprintf(stderr, "Error opening floppy disk image: %s\n", strerror(errno));
    return EXIT_FAILURE;
  }

  floppy_disk disk;
  fread(&disk, sizeof(floppy_disk), 1, disk_image);
  fclose(disk_image);

  // Parse the boot sector to get the number of sectors and the location of the FAT
  unsigned char sectors_per_fat = disk.boot_sector[11];
  unsigned char number_of_fats = disk.boot_sector[16];
  unsigned short root_directory_sector = *((unsigned short *)&disk.boot_sector[17]);

  // Parse the FAT to find the location of the data sectors
  unsigned char *fat = disk.fat;
  unsigned char *data_sectors = disk.data_sectors;
  for (int i = 0; i < FAT_ENTRIES; i++) {
    unsigned char entry = fat[i];
    if (entry != 0) {
      if (entry < FAT_ENTRIES) {
        // This is a FAT entry for a subdirectory
        fprintf(stderr, "Error: Subdirectories not supported\n");
        return EXIT_FAILURE;
      } else {
        // This is a FAT entry for a data sector
        memcpy(data_sectors, &disk.boot_sector[entry * SECTOR_SIZE], SECTOR_SIZE);
        data_sectors += SECTOR_SIZE;
      }
    }
  }

  // Parse the root directory to find the files
  unsigned char *root_directory = disk.root_directory;
  for (int i = 0; i < 16; i++) {
    unsigned char *file = root_directory + i * 32;

    // Check if this is a valid file entry
    if (file[0] == 0xE5 || file[0] == 0x00) {
      continue;
    }

    // Parse the file entry to get the file name and size
    char file_name[12];
    memset(file_name, 0, sizeof(file_name));
    for (int j = 0; j < 11; j++) {
      file_name[j] = file[j];
    }

    unsigned short file_size = *((unsigned short *)&file[28]);

    // Print the file name and size
    printf("%s (%u bytes)\n", file_name, file_size);
  }

  return EXIT_SUCCESS;
}