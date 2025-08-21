//GEMINI-pro DATASET v1.0 Category: System boot optimizer ; Style: authentic
#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include <limits.h>
#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/mman.h>
#include <sys/stat.h>

#define BOOT_SIGNATURE 0xaa55
#define BOOT_SECTOR_SIZE 512

typedef struct {
  uint8_t signature[2];
  uint16_t oem_id[2];
  uint16_t sector_size;
  uint8_t sectors_per_cluster;
  uint16_t reserved_sectors;
  uint8_t num_fats;
  uint16_t num_root_entries;
  uint16_t num_sectors_small;
  uint8_t media_descriptor;
  uint16_t sectors_per_fat;
  uint16_t sectors_per_track;
  uint16_t num_heads;
  uint32_t hidden_sectors;
  uint32_t allocated_sectors;
  uint32_t fat_length_sectors;
  uint16_t sectors_per_fat_small;
  uint16_t extended_signature;
  uint32_t volume_serial_number;
  char volume_label[11];
  char file_system_type[8];
} __attribute__((packed)) BootSector;

typedef struct {
  uint8_t filename[8];
  uint8_t extension[3];
  uint8_t attributes;
  uint16_t reserved;
  uint16_t creation_time;
  uint16_t creation_date;
  uint16_t last_access_date;
  uint16_t first_cluster_high;
  uint16_t last_modified_time;
  uint16_t last_modified_date;
  uint16_t first_cluster_low;
  uint32_t file_size;
} __attribute__((packed)) DirectoryEntry;

typedef struct {
  uint32_t entry_count;
  DirectoryEntry directory_entries[0];
} Directory;

static int compare_directory_entry(const void *a, const void *b) {
  return strcmp(((DirectoryEntry *)a)->filename, ((DirectoryEntry *)b)->filename);
}

static uint32_t find_last_used_cluster(int fd) {
  uint32_t last_used_cluster = 0;
  uint8_t fat_buffer[BOOT_SECTOR_SIZE];
  if (lseek(fd, sizeof(BootSector), SEEK_SET) == -1) {
    perror("lseek");
    return last_used_cluster;
  }
  while (true) {
    if (read(fd, fat_buffer, BOOT_SECTOR_SIZE) != BOOT_SECTOR_SIZE) {
      perror("read");
      break;
    }
    for (int i = 0; i < BOOT_SECTOR_SIZE / 4; i++) {
      uint32_t cluster = *(uint32_t *)&fat_buffer[i * 4];
      if (cluster == 0x0ffffff7 || cluster == 0x0ffffff8) {
        return last_used_cluster;
      }
      if (cluster != 0x00000000) {
        last_used_cluster = cluster;
      }
    }
  }
  return last_used_cluster;
}

static void optimize_directory(int fd, uint32_t first_cluster, uint32_t last_used_cluster) {
  Directory directory;
  uint8_t buffer[BOOT_SECTOR_SIZE];
  uint32_t offset = first_cluster * BOOT_SECTOR_SIZE;
  if (lseek(fd, offset, SEEK_SET) == -1) {
    perror("lseek");
    return;
  }
  while (offset <= last_used_cluster * BOOT_SECTOR_SIZE) {
    DirectoryEntry *directory_entry;
    if (read(fd, buffer, BOOT_SECTOR_SIZE) != BOOT_SECTOR_SIZE) {
      perror("read");
      break;
    }
    directory.entry_count = 0;
    for (int i = 0; i < BOOT_SECTOR_SIZE / sizeof(DirectoryEntry); i++) {
      directory_entry = &directory.directory_entries[directory.entry_count++];
      memcpy(directory_entry, &buffer[i * sizeof(DirectoryEntry)], sizeof(DirectoryEntry));
      if (directory_entry->filename[0] == 0x00) {
        break;
      }
    }
    qsort(directory.directory_entries, directory.entry_count, sizeof(DirectoryEntry), compare_directory_entry);
    lseek(fd, offset, SEEK_SET);
    for (int i = 0; i < directory.entry_count; i++) {
      directory_entry = &directory.directory_entries[i];
      memcpy(&buffer[i * sizeof(DirectoryEntry)], directory_entry, sizeof(DirectoryEntry));
    }
    write(fd, buffer, BOOT_SECTOR_SIZE);
    offset += BOOT_SECTOR_SIZE;
  }
}

int main(int argc, char *argv[]) {
  int fd;
  BootSector boot_sector;
  DirectoryEntry *directory_entry;
  uint32_t last_used_cluster;
  if (argc != 2) {
    fprintf(stderr, "Usage: %s <image.img>\n", argv[0]);
    return EXIT_FAILURE;
  }
  if ((fd = open(argv[1], O_RDWR)) == -1) {
    perror("open");
    return EXIT_FAILURE;
  }
  if (read(fd, &boot_sector, sizeof(BootSector)) != sizeof(BootSector)) {
    perror("read");
    close(fd);
    return EXIT_FAILURE;
  }
  if (boot_sector.signature[0] != 0x55 || boot_sector.signature[1] != 0xaa) {
    fprintf(stderr, "Invalid FAT16 boot sector\n");
    close(fd);
    return EXIT_FAILURE;
  }
  last_used_cluster = find_last_used_cluster(fd);
  if (last_used_cluster == 0) {
    fprintf(stderr, "No FAT16 filesystems found\n");
    close(fd);
    return EXIT_FAILURE;
  }
  for (int cluster = 2; cluster <= last_used_cluster; cluster++) {
    uint32_t offset = cluster * BOOT_SECTOR_SIZE;
    if (lseek(fd, offset, SEEK_SET) == -1) {
      perror("lseek");
      close(fd);
      return EXIT_FAILURE;
    }
    if (read(fd, &directory_entry, sizeof(DirectoryEntry)) != sizeof(DirectoryEntry)) {
      perror("read");
      close(fd);
      return EXIT_FAILURE;
    }
    if (directory_entry->filename[0] == 0x00) {
      continue;
    }
    optimize_directory(fd, cluster, last_used_cluster);
  }
  close(fd);
  return EXIT_SUCCESS;
}