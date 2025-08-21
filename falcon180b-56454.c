//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 1024
#define MAX_FILES 100

typedef struct {
    char name[32];
    int size;
} File;

typedef struct {
    File files[MAX_FILES];
    int num_files;
} FileSystem;

void init(FileSystem* fs) {
    fs->num_files = 0;
}

int create(FileSystem* fs, char* filename, int size) {
    if (fs->num_files >= MAX_FILES) {
        printf("Error: File system is full.\n");
        return -1;
    }

    File* file = &fs->files[fs->num_files];
    strcpy(file->name, filename);
    file->size = size;

    fs->num_files++;

    return 0;
}

int read(FileSystem* fs, char* filename, void* buffer, int size) {
    for (int i = 0; i < fs->num_files; i++) {
        if (strcmp(fs->files[i].name, filename) == 0) {
            if (fs->files[i].size < size) {
                printf("Error: File is too small.\n");
                return -1;
            }

            memcpy(buffer, fs->files[i].name, size);
            return 0;
        }
    }

    printf("Error: File not found.\n");
    return -1;
}

int write(FileSystem* fs, char* filename, void* buffer, int size) {
    for (int i = 0; i < fs->num_files; i++) {
        if (strcmp(fs->files[i].name, filename) == 0) {
            if (fs->files[i].size < size) {
                printf("Error: File is too small.\n");
                return -1;
            }

            memcpy(fs->files[i].name, buffer, size);
            return 0;
        }
    }

    printf("Error: File not found.\n");
    return -1;
}

int delete(FileSystem* fs, char* filename) {
    for (int i = 0; i < fs->num_files; i++) {
        if (strcmp(fs->files[i].name, filename) == 0) {
            fs->files[i] = fs->files[--fs->num_files];
            return 0;
        }
    }

    printf("Error: File not found.\n");
    return -1;
}

int main() {
    FileSystem fs;
    init(&fs);

    create(&fs, "test.txt", 10);
    read(&fs, "test.txt", "Hello", 5);
    write(&fs, "test.txt", "World", 5);
    delete(&fs, "test.txt");

    return 0;
}