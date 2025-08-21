//Code Llama-13B DATASET v1.0 Category: File system simulation ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

#define MAX_FILES 100
#define MAX_BLOCKS 1000
#define MAX_FILENAME 255
#define MAX_CONTENT 10000

struct file {
    char name[MAX_FILENAME];
    int size;
    int blocks[MAX_BLOCKS];
};

struct directory {
    struct file files[MAX_FILES];
    int num_files;
};

struct disk {
    struct directory dirs[MAX_BLOCKS];
    int num_dirs;
};

void init_disk(struct disk *disk) {
    for (int i = 0; i < MAX_BLOCKS; i++) {
        disk->dirs[i].num_files = 0;
    }
    disk->num_dirs = 0;
}

void create_file(struct disk *disk, char *filename, int size) {
    int dir_index = rand() % MAX_BLOCKS;
    struct directory *dir = &disk->dirs[dir_index];
    if (dir->num_files < MAX_FILES) {
        int file_index = dir->num_files;
        struct file *file = &dir->files[file_index];
        strcpy(file->name, filename);
        file->size = size;
        for (int i = 0; i < size; i++) {
            file->blocks[i] = rand() % MAX_BLOCKS;
        }
        dir->num_files++;
    }
}

void delete_file(struct disk *disk, char *filename) {
    for (int i = 0; i < MAX_BLOCKS; i++) {
        struct directory *dir = &disk->dirs[i];
        for (int j = 0; j < dir->num_files; j++) {
            struct file *file = &dir->files[j];
            if (strcmp(file->name, filename) == 0) {
                for (int k = j + 1; k < dir->num_files; k++) {
                    dir->files[k - 1] = dir->files[k];
                }
                dir->num_files--;
                return;
            }
        }
    }
}

void list_files(struct disk *disk) {
    for (int i = 0; i < MAX_BLOCKS; i++) {
        struct directory *dir = &disk->dirs[i];
        for (int j = 0; j < dir->num_files; j++) {
            struct file *file = &dir->files[j];
            printf("%s: %d blocks\n", file->name, file->size);
        }
    }
}

int main() {
    struct disk disk;
    init_disk(&disk);
    create_file(&disk, "file1.txt", 5);
    create_file(&disk, "file2.txt", 10);
    create_file(&disk, "file3.txt", 15);
    delete_file(&disk, "file2.txt");
    list_files(&disk);
    return 0;
}