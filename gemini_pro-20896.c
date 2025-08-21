//GEMINI-pro DATASET v1.0 Category: Data recovery tool ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#define SECTOR_SIZE 512

// Function to read a sector from a disk
int read_sector(int fd, int sector_num, char *buf) {
  if (lseek(fd, sector_num * SECTOR_SIZE, SEEK_SET) < 0) {
    perror("lseek");
    return -1;
  }
  if (read(fd, buf, SECTOR_SIZE) != SECTOR_SIZE) {
    perror("read");
    return -1;
  }
  return 0;
}

// Function to write a sector to a disk
int write_sector(int fd, int sector_num, char *buf) {
  if (lseek(fd, sector_num * SECTOR_SIZE, SEEK_SET) < 0) {
    perror("lseek");
    return -1;
  }
  if (write(fd, buf, SECTOR_SIZE) != SECTOR_SIZE) {
    perror("write");
    return -1;
  }
  return 0;
}

// Function to scan a disk for lost files
void scan_disk(char *disk_path) {
  int fd = open(disk_path, O_RDWR);
  if (fd < 0) {
    perror("open");
    return;
  }

  // Read the boot sector
  char boot_sector[SECTOR_SIZE];
  if (read_sector(fd, 0, boot_sector) < 0) {
    perror("read_sector");
    close(fd);
    return;
  }

  // Get the number of sectors in the disk
  int num_sectors = *((int *)(boot_sector + 19));

  // Create a buffer to store a sector
  char sector_buf[SECTOR_SIZE];

  // Scan the disk for lost files
  for (int i = 1; i < num_sectors; i++) {
    // Read the sector
    if (read_sector(fd, i, sector_buf) < 0) {
      perror("read_sector");
      close(fd);
      return;
    }

    // Check if the sector contains a lost file
    if (strstr(sector_buf, "FAT32") != NULL) {
      // Found a FAT32 file system
      printf("Found FAT32 file system at sector %d\n", i);

      // Get the FAT table
      int fat_table_sector = *((int *)(boot_sector + 48));
      char fat_table[SECTOR_SIZE];
      if (read_sector(fd, fat_table_sector, fat_table) < 0) {
        perror("read_sector");
        close(fd);
        return;
      }

      // Get the root directory
      int root_directory_sector = *((int *)(boot_sector + 44));
      char root_directory[SECTOR_SIZE];
      if (read_sector(fd, root_directory_sector, root_directory) < 0) {
        perror("read_sector");
        close(fd);
        return;
      }

      // Scan the root directory for lost files
      for (int j = 0; j < SECTOR_SIZE; j += 32) {
        // Get the file name
        char file_name[11];
        strncpy(file_name, root_directory + j, 11);

        // Get the file size
        int file_size = *((int *)(root_directory + j + 28));

        // Check if the file is lost
        if (file_size == 0) {
          printf("Found lost file: %s\n", file_name);

          // Recover the file
          int cluster_num = *((int *)(root_directory + j + 20));
          char file_data[file_size];
          int num_clusters = file_size / SECTOR_SIZE;
          if (file_size % SECTOR_SIZE != 0) {
            num_clusters++;
          }
          for (int k = 0; k < num_clusters; k++) {
            // Get the sector number of the cluster
            int sector_num = *((int *)(fat_table + (cluster_num * 4)));

            // Read the sector
            if (read_sector(fd, sector_num, sector_buf) < 0) {
              perror("read_sector");
              close(fd);
              return;
            }

            // Copy the file data from the sector
            memcpy(file_data + (k * SECTOR_SIZE), sector_buf, SECTOR_SIZE);

            // Get the next cluster number
            cluster_num = *((int *)(fat_table + (cluster_num * 4) + 1));
          }

          // Write the file data to a new file
          FILE *fp = fopen(file_name, "wb");
          if (fp == NULL) {
            perror("fopen");
            close(fd);
            return;
          }
          fwrite(file_data, 1, file_size, fp);
          fclose(fp);
        }
      }
    }
  }

  // Close the disk
  close(fd);
}

int main(int argc, char **argv) {
  if (argc != 2) {
    printf("Usage: %s <disk_path>\n", argv[0]);
    return 1;
  }

  // Scan the disk for lost files
  scan_disk(argv[1]);

  return 0;
}