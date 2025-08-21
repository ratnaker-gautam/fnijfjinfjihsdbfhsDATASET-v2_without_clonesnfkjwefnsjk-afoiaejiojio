//GEMINI-pro DATASET v1.0 Category: Data recovery tool ; Style: retro
/*
             _
            (_)
        .-----`-.
       /  _   _  \
       \_| |_| |_/
         | . | . |
         | | | | |
         | | | | |
         | | | | |
         | | | | |
         | | | | |
         | | | | |
         | | | | |
         | | | | |
         |_|_|_|_|
         |   |   |
         |___|___|
          |   |
          |   |
          |___|
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SECTOR_SIZE 512
#define MAX_SECTORS 1024
#define MAX_FILES 16

typedef struct {
    char name[8];
    int size;
    int start_sector;
} file_entry;

file_entry files[MAX_FILES];
int num_files;

unsigned char buffer[SECTOR_SIZE];
unsigned char fat[MAX_SECTORS];
unsigned char data[MAX_SECTORS * SECTOR_SIZE];

void load_fat() {
    FILE *fp = fopen("fat.bin", "rb");
    fread(fat, SECTOR_SIZE, 1, fp);
    fclose(fp);
}

void load_data() {
    FILE *fp = fopen("data.bin", "rb");
    fread(data, SECTOR_SIZE, MAX_SECTORS, fp);
    fclose(fp);
}

void load_files() {
    for (int i = 0; i < MAX_FILES; i++) {
        files[i].name[0] = '\0';
        files[i].size = 0;
        files[i].start_sector = -1;
    }

    num_files = 0;

    for (int i = 0; i < MAX_SECTORS; i++) {
        if (fat[i] == 0xFF) {
            continue;
        }

        if (fat[i] == 0x00) {
            if (num_files > 0) {
                files[num_files - 1].size = i - files[num_files - 1].start_sector;
            }
            break;
        }

        if (num_files == MAX_FILES) {
            break;
        }

        if (files[num_files].name[0] == '\0') {
            memcpy(files[num_files].name, &data[i * SECTOR_SIZE + 0], 8);
            files[num_files].start_sector = i + 1;
        }
    }
}

void recover_files() {
    for (int i = 0; i < num_files; i++) {
        FILE *fp = fopen(files[i].name, "wb");
        fwrite(&data[files[i].start_sector * SECTOR_SIZE], SECTOR_SIZE, files[i].size, fp);
        fclose(fp);

        printf("Recovered file: %s\n", files[i].name);
    }
}

int main() {
    load_fat();
    load_data();
    load_files();
    recover_files();

    return 0;
}