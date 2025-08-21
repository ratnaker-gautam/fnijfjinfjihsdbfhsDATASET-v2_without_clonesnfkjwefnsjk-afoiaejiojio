//GEMINI-pro DATASET v1.0 Category: System boot optimizer ; Style: immersive
#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>

#define SECTOR_SIZE 512
#define DISK_SIZE (64 * 1024 * 1024 / SECTOR_SIZE)
#define BOOT_SECTOR_SIZE 32
#define MBR_SIZE 512
#define MAX_PARTITIONS 4

typedef struct {
  uint8_t boot_indicator;
  uint8_t start_head;
  uint8_t start_sector;
  uint8_t start_cylinder;
  uint8_t type;
  uint8_t end_head;
  uint8_t end_sector;
  uint8_t end_cylinder;
  uint32_t start_lba;
  uint32_t num_sectors;
} partition_t;

typedef struct {
  uint8_t size;
  uint8_t signature[4];
  partition_t partitions[MAX_PARTITIONS];
} mbr_t;

uint8_t disk[DISK_SIZE];
mbr_t *mbr = (mbr_t *) disk;

void write_mbr() {
  mbr->size = MBR_SIZE;
  mbr->signature[0] = 0x55;
  mbr->signature[1] = 0xaa;
}

void read_sector(uint32_t sector, uint8_t *buffer) {
  memcpy(buffer, &disk[sector * SECTOR_SIZE], SECTOR_SIZE);
}

void write_sector(uint32_t sector, uint8_t *buffer) {
  memcpy(&disk[sector * SECTOR_SIZE], buffer, SECTOR_SIZE);
}

void create_partition(uint32_t start_lba, uint32_t num_sectors, uint8_t type) {
  for (int i = 0; i < MAX_PARTITIONS; i++) {
    if (mbr->partitions[i].start_lba == 0) {
      mbr->partitions[i].start_lba = start_lba;
      mbr->partitions[i].num_sectors = num_sectors;
      mbr->partitions[i].type = type;
      break;
    }
  }
}

void print_partition(partition_t *partition) {
  printf("Start LBA: %u\n", partition->start_lba);
  printf("Number of sectors: %u\n", partition->num_sectors);
  printf("Type: %u\n", partition->type);
}

void print_mbr() {
  printf("MBR size: %u\n", mbr->size);
  printf("MBR signature: %02x%02x%02x%02x\n", mbr->signature[0], mbr->signature[1], mbr->signature[2], mbr->signature[3]);
  for (int i = 0; i < MAX_PARTITIONS; i++) {
    if (mbr->partitions[i].start_lba != 0) {
      print_partition(&mbr->partitions[i]);
    }
  }
}

int main() {
  write_mbr();
  create_partition(100, 1000, 0x83);
  create_partition(1100, 1000, 0x83);
  print_mbr();
  return 0;
}