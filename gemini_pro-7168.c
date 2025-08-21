//GEMINI-pro DATASET v1.0 Category: Data recovery tool ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SECTOR_SIZE 512
#define DISK_SIZE (1024 * 1024 * 1024)

typedef struct {
    char name[64];
    int start_sector;
    int end_sector;
} file_entry_t;

typedef struct {
    char name[64];
    int num_files;
    file_entry_t files[100];
} directory_entry_t;

char disk[DISK_SIZE];

void read_disk() {
    FILE *fp = fopen("disk.img", "rb");
    fread(disk, DISK_SIZE, 1, fp);
    fclose(fp);
}

void write_disk() {
    FILE *fp = fopen("disk.img", "wb");
    fwrite(disk, DISK_SIZE, 1, fp);
    fclose(fp);
}

void create_directory(char *name) {
    directory_entry_t *directory = (directory_entry_t *) &disk[0];
    strcpy(directory->name, name);
    directory->num_files = 0;
}

void create_file(char *name, int start_sector, int end_sector) {
    directory_entry_t *directory = (directory_entry_t *) &disk[0];
    file_entry_t *file = &directory->files[directory->num_files++];
    strcpy(file->name, name);
    file->start_sector = start_sector;
    file->end_sector = end_sector;
}

void delete_file(char *name) {
    directory_entry_t *directory = (directory_entry_t *) &disk[0];
    for (int i = 0; i < directory->num_files; i++) {
        if (strcmp(directory->files[i].name, name) == 0) {
            for (int j = i + 1; j < directory->num_files; j++) {
                directory->files[j - 1] = directory->files[j];
            }
            directory->num_files--;
            break;
        }
    }
}

void recover_file(char *name) {
    directory_entry_t *directory = (directory_entry_t *) &disk[0];
    for (int i = 0; i < directory->num_files; i++) {
        if (strcmp(directory->files[i].name, name) == 0) {
            FILE *fp = fopen(name, "wb");
            for (int j = directory->files[i].start_sector; j <= directory->files[i].end_sector; j++) {
                fwrite(&disk[j * SECTOR_SIZE], SECTOR_SIZE, 1, fp);
            }
            fclose(fp);
            break;
        }
    }
}

int main() {
    read_disk();
    create_directory("root");
    create_file("file1.txt", 10, 15);
    create_file("file2.txt", 20, 25);
    delete_file("file2.txt");
    recover_file("file1.txt");
    write_disk();
    return 0;
}