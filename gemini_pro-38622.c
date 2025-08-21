//GEMINI-pro DATASET v1.0 Category: Data recovery tool ; Style: minimalist
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUFFER_SIZE 4096
#define SECTOR_SIZE 512
#define MAX_SECTORS_PER_FILE 1000000

// Global variables
FILE *disk;
FILE *recovered_file;
unsigned char buffer[BUFFER_SIZE];
unsigned char sector[SECTOR_SIZE];
unsigned long long current_sector;
unsigned long long current_file_size;
char *output_file_name;

// Function prototypes
void open_disk(char *disk_name);
void close_disk();
void read_sector(unsigned long long sector_number);
void write_sector(unsigned long long sector_number);
void recover_file(char *file_name);
bool is_valid_sector();
bool is_end_of_file();

int main(int argc, char *argv[]) {
  if (argc < 3) {
    printf("Usage: %s <disk image> <output file>\n", argv[0]);
    return 1;
  }

  open_disk(argv[1]);
  output_file_name = argv[2];

  // Iterate over all sectors on the disk
  for (current_sector = 0; current_sector < MAX_SECTORS_PER_FILE; current_sector++) {
    read_sector(current_sector);

    // Check if the sector is valid
    if (!is_valid_sector()) {
      continue;
    }

    // Check if the sector is the start of a file
    if (sector[0] == 0xE5) {
      // Get the file name from the sector
      char file_name[12];
      memcpy(file_name, sector + 1, 11);
      file_name[11] = '\0';

      // Recover the file
      recover_file(file_name);
    }

    // Check if the sector is the end of a file
    if (is_end_of_file()) {
      break;
    }
  }

  close_disk();

  return 0;
}

void open_disk(char *disk_name) {
  disk = fopen(disk_name, "rb");
  if (disk == NULL) {
    printf("Error opening disk image: %s\n", disk_name);
    exit(1);
  }
}

void close_disk() {
  fclose(disk);
}

void read_sector(unsigned long long sector_number) {
  fseek(disk, sector_number * SECTOR_SIZE, SEEK_SET);
  fread(buffer, BUFFER_SIZE, 1, disk);
  memcpy(sector, buffer, SECTOR_SIZE);
}

void write_sector(unsigned long long sector_number) {
  fseek(disk, sector_number * SECTOR_SIZE, SEEK_SET);
  fwrite(buffer, BUFFER_SIZE, 1, disk);
}

void recover_file(char *file_name) {
  recovered_file = fopen(output_file_name, "wb");
  if (recovered_file == NULL) {
    printf("Error opening output file: %s\n", output_file_name);
    exit(1);
  }

  current_file_size = 0;

  while (true) {
    // Read the next sector
    read_sector(current_sector++);

    // Check if the sector is valid
    if (!is_valid_sector()) {
      break;
    }

    // Write the sector to the output file
    fwrite(sector + 1, SECTOR_SIZE - 1, 1, recovered_file);
    current_file_size += SECTOR_SIZE - 1;

    // Check if the sector is the end of the file
    if (is_end_of_file()) {
      break;
    }
  }

  fclose(recovered_file);
}

bool is_valid_sector() {
  return sector[0] != 0x00 && sector[0] != 0xE5;
}

bool is_end_of_file() {
  return sector[0] == 0xE5 && sector[1] == 0xFF;
}