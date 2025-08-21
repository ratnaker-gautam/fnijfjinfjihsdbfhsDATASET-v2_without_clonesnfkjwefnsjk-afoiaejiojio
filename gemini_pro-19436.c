//GEMINI-pro DATASET v1.0 Category: System boot optimizer ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>

#define SECTOR_SIZE 512

int main(int argc, char *argv[]) {
  // Check if the user provided a filename
  if (argc != 2) {
    printf("Usage: %s <filename>\n", argv[0]);
    return EXIT_FAILURE;
  }

  // Open the file
  int fd = open(argv[1], O_RDWR);
  if (fd == -1) {
    perror("open");
    return EXIT_FAILURE;
  }

  // Read the first sector
  char sector[SECTOR_SIZE];
  if (read(fd, sector, SECTOR_SIZE) != SECTOR_SIZE) {
    perror("read");
    return EXIT_FAILURE;
  }

  // Check if the first sector is a boot sector
  if (sector[0] != 0xEB || sector[1] != 0x3C || sector[2] != 0x90) {
    printf("%s is not a boot sector\n", argv[1]);
    return EXIT_FAILURE;
  }

  // Get the partition table
  struct partition_table {
    unsigned char boot_indicator;
    unsigned char starting_head;
    unsigned char starting_sector;
    unsigned char starting_cylinder;
    unsigned char system_type_code;
    unsigned char ending_head;
    unsigned char ending_sector;
    unsigned char ending_cylinder;
    unsigned int relative_sector;
    unsigned int number_of_sectors;
  } *partition_table = (struct partition_table *)(sector + 0x1BE);

  // Find the first non-empty partition
  int i;
  for (i = 0; i < 4; i++) {
    if (partition_table[i].system_type_code != 0x00)
      break;
  }

  if (i == 4) {
    printf("No non-empty partitions found\n");
    return EXIT_FAILURE;
  }

  // Get the starting sector of the partition
  unsigned int starting_sector =
      partition_table[i].relative_sector + partition_table[i].starting_sector;

  // Seek to the starting sector of the partition
  if (lseek(fd, starting_sector * SECTOR_SIZE, SEEK_SET) == -1) {
    perror("lseek");
    return EXIT_FAILURE;
  }

  // Read the first sector of the partition
  if (read(fd, sector, SECTOR_SIZE) != SECTOR_SIZE) {
    perror("read");
    return EXIT_FAILURE;
  }

  // Check if the first sector of the partition is a fat16 boot sector
  if (sector[0x00] != 0x41 || sector[0x01] != 0x52 || sector[0x02] != 0x52 ||
      sector[0x03] != 0x00) {
    printf("%s is not a fat16 boot sector\n", argv[1]);
    return EXIT_FAILURE;
  }

  // Get the number of FAT sectors
  unsigned short number_of_fat_sectors =
      ((sector[0x16] << 8) | sector[0x17]) * sector[0x0D];

  // Get the number of sectors per cluster
  unsigned char sectors_per_cluster = sector[0x0D];

  // Calculate the number of data sectors
  unsigned int number_of_data_sectors =
      sector[0x13] * sector[0x14] - number_of_fat_sectors;

  // Calculate the number of clusters
  unsigned int number_of_clusters = number_of_data_sectors / sectors_per_cluster;

  // Get the first cluster of the root directory
  unsigned short first_cluster_of_root_directory =
      ((sector[0x26] << 8) | sector[0x27]);

  // Calculate the starting sector of the root directory
  unsigned int starting_sector_of_root_directory =
      starting_sector + number_of_fat_sectors + first_cluster_of_root_directory *
                                                    sectors_per_cluster;

  // Seek to the starting sector of the root directory
  if (lseek(fd, starting_sector_of_root_directory * SECTOR_SIZE, SEEK_SET) ==
      -1) {
    perror("lseek");
    return EXIT_FAILURE;
  }

  // Read the root directory
  char root_directory[SECTOR_SIZE * 14];
  if (read(fd, root_directory, SECTOR_SIZE * 14) != SECTOR_SIZE * 14) {
    perror("read");
    return EXIT_FAILURE;
  }

  // Find the first non-empty directory entry
  struct directory_entry {
    char filename[8];
    char extension[3];
    unsigned char attributes;
    unsigned char reserved;
    unsigned char creation_time_hours;
    unsigned char creation_time_minutes;
    unsigned char creation_time_seconds;
    unsigned char creation_date_day;
    unsigned char creation_date_month;
    unsigned char creation_date_year;
    unsigned char last_access_date_day;
    unsigned char last_access_date_month;
    unsigned char last_access_date_year;
    unsigned char last_write_time_hours;
    unsigned char last_write_time_minutes;
    unsigned char last_write_time_seconds;
    unsigned short first_cluster_high;
    unsigned short first_cluster_low;
    unsigned int file_size;
  } *directory_entry =
      (struct directory_entry *)(root_directory + (32 * 0));

  while (directory_entry->filename[0] == 0x00 ||
         strcmp(directory_entry->filename, ".") == 0 ||
         strcmp(directory_entry->filename, "..") == 0) {
    directory_entry++;
  }

  // Print the filename
  printf("%s", directory_entry->filename);

  // Check if the file is a directory
  if (directory_entry->attributes & 0x10) {
    printf(" (directory)\n");
  } else {
    printf(" (file)\n");
  }

  // Print the file size
  printf("  File size: %u bytes\n", directory_entry->file_size);

  // Print the first cluster of the file
  printf("  First cluster: %u\n",
         directory_entry->first_cluster_high << 16 | directory_entry->first_cluster_low);

  // Close the file
  if (close(fd) == -1) {
    perror("close");
    return EXIT_FAILURE;
  }

  return EXIT_SUCCESS;
}