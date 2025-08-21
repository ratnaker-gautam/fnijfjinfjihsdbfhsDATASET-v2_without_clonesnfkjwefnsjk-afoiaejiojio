//GEMINI-pro DATASET v1.0 Category: System boot optimizer ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <errno.h>

#define BUFSIZE 4096

int main(int argc, char *argv[]) {
  // Open the boot device
  int fd = open("/dev/sda", O_RDWR);
  if (fd < 0) {
    perror("open");
    return 1;
  }

  // Read the first sector of the boot device
  char buf[BUFSIZE];
  if (read(fd, buf, BUFSIZE) < 0) {
    perror("read");
    return 1;
  }

  // Parse the boot sector
  struct boot_sector {
    unsigned char jump[3];
    unsigned char oem_id[8];
    unsigned short sector_size;
    unsigned char sectors_per_cluster;
    unsigned short reserved_sectors;
    unsigned char num_fats;
    unsigned short root_dir_entries;
    unsigned short total_sectors;
    unsigned char media_descriptor;
    unsigned short fat_size;
    unsigned short sectors_per_track;
    unsigned short num_heads;
    unsigned int hidden_sectors;
    unsigned int total_sectors_large;
  } __attribute__((packed));

  struct boot_sector *bs = (struct boot_sector *)buf;

  // Check if the boot sector is valid
  if (bs->jump[0] != 0xeb || bs->jump[1] != 0x3c || bs->jump[2] != 0x90) {
    fprintf(stderr, "Invalid boot sector\n");
    return 1;
  }

  // Print information about the boot sector
  printf("Boot sector:\n");
  printf("  OEM ID: %s\n", bs->oem_id);
  printf("  Sector size: %d bytes\n", bs->sector_size);
  printf("  Sectors per cluster: %d\n", bs->sectors_per_cluster);
  printf("  Reserved sectors: %d\n", bs->reserved_sectors);
  printf("  Number of FATs: %d\n", bs->num_fats);
  printf("  Root directory entries: %d\n", bs->root_dir_entries);
  printf("  Total sectors: %d\n", bs->total_sectors);
  printf("  Media descriptor: %d\n", bs->media_descriptor);
  printf("  FAT size: %d sectors\n", bs->fat_size);
  printf("  Sectors per track: %d\n", bs->sectors_per_track);
  printf("  Number of heads: %d\n", bs->num_heads);
  printf("  Hidden sectors: %d\n", bs->hidden_sectors);
  printf("  Total sectors (large): %d\n", bs->total_sectors_large);

  // Close the boot device
  close(fd);

  return 0;
}