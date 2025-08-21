//GEMINI-pro DATASET v1.0 Category: File system simulation ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SECTOR_SIZE 512
#define MAX_SECTORS 1024
#define MAX_FILES 16
#define MAX_FILE_SIZE (SECTOR_SIZE * 10)

typedef struct {
    char name[32];
    int size;
    int sectors[MAX_FILE_SIZE];
} File;

typedef struct {
    File files[MAX_FILES];
    int num_files;
    int free_sectors[MAX_SECTORS];
    int num_free_sectors;
} FileSystem;

FileSystem fs;

void init_fs() {
    fs.num_files = 0;
    fs.num_free_sectors = MAX_SECTORS;
    for (int i = 0; i < MAX_SECTORS; i++) {
        fs.free_sectors[i] = i;
    }
}

int create_file(char *name) {
    if (fs.num_files == MAX_FILES) {
        return -1;
    }

    strcpy(fs.files[fs.num_files].name, name);
    fs.files[fs.num_files].size = 0;
    fs.num_files++;

    return 0;
}

int write_file(char *name, char *data, int size) {
    File *file = NULL;

    for (int i = 0; i < fs.num_files; i++) {
        if (strcmp(fs.files[i].name, name) == 0) {
            file = &fs.files[i];
            break;
        }
    }

    if (file == NULL) {
        return -1;
    }

    if (file->size + size > MAX_FILE_SIZE) {
        return -1;
    }

    for (int i = 0; i < size; i++) {
        if (fs.num_free_sectors == 0) {
            return -1;
        }

        int sector = fs.free_sectors[fs.num_free_sectors - 1];
        fs.free_sectors[fs.num_free_sectors - 1] = -1;
        fs.num_free_sectors--;

        file->sectors[file->size++] = sector;
        memcpy((void *) (sector * SECTOR_SIZE), &data[i], 1);
    }

    return 0;
}

int read_file(char *name, char *data, int size) {
    File *file = NULL;

    for (int i = 0; i < fs.num_files; i++) {
        if (strcmp(fs.files[i].name, name) == 0) {
            file = &fs.files[i];
            break;
        }
    }

    if (file == NULL) {
        return -1;
    }

    if (size > file->size) {
        return -1;
    }

    for (int i = 0; i < size; i++) {
        memcpy(&data[i], (void *) (file->sectors[i] * SECTOR_SIZE), 1);
    }

    return 0;
}

int delete_file(char *name) {
    File *file = NULL;

    for (int i = 0; i < fs.num_files; i++) {
        if (strcmp(fs.files[i].name, name) == 0) {
            file = &fs.files[i];
            break;
        }
    }

    if (file == NULL) {
        return -1;
    }

    for (int i = 0; i < file->size; i++) {
        fs.free_sectors[fs.num_free_sectors++] = file->sectors[i];
    }

    fs.num_files--;

    return 0;
}

int main() {
    init_fs();

    create_file("test.txt");
    write_file("test.txt", "Hello, world!", 13);

    char data[13];
    read_file("test.txt", data, 13);

    printf("%s\n", data);

    delete_file("test.txt");

    return 0;
}