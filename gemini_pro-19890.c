//GEMINI-pro DATASET v1.0 Category: File system simulation ; Style: Ada Lovelace
/* A File System Simulation in Ada Lovelace Style */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Constants */
#define MAX_FILES 100
#define MAX_FILE_SIZE 1024

/* Data structures */
typedef struct {
    char name[32];
    int size;
    char data[MAX_FILE_SIZE];
} File;

typedef struct {
    File files[MAX_FILES];
    int num_files;
} FileSystem;

/* Functions */
void init_file_system(FileSystem *fs);
void create_file(FileSystem *fs, char *name, int size);
void delete_file(FileSystem *fs, char *name);
void write_file(FileSystem *fs, char *name, char *data, int size);
void read_file(FileSystem *fs, char *name);
void list_files(FileSystem *fs);

/* Main program */
int main() {
    FileSystem fs;

    init_file_system(&fs);

    create_file(&fs, "hello.txt", 12);
    write_file(&fs, "hello.txt", "Hello, world!", 12);
    read_file(&fs, "hello.txt");

    create_file(&fs, "goodbye.txt", 10);
    write_file(&fs, "goodbye.txt", "Goodbye, world!", 10);
    read_file(&fs, "goodbye.txt");

    list_files(&fs);

    delete_file(&fs, "hello.txt");
    delete_file(&fs, "goodbye.txt");

    list_files(&fs);

    return 0;
}

/* Function definitions */
void init_file_system(FileSystem *fs) {
    fs->num_files = 0;
}

void create_file(FileSystem *fs, char *name, int size) {
    if (fs->num_files >= MAX_FILES) {
        printf("Error: Too many files\n");
        return;
    }

    strcpy(fs->files[fs->num_files].name, name);
    fs->files[fs->num_files].size = size;
    fs->num_files++;
}

void delete_file(FileSystem *fs, char *name) {
    int i;

    for (i = 0; i < fs->num_files; i++) {
        if (strcmp(fs->files[i].name, name) == 0) {
            fs->num_files--;
            memmove(&fs->files[i], &fs->files[i + 1], (fs->num_files - i) * sizeof(File));
            return;
        }
    }

    printf("Error: File not found\n");
}

void write_file(FileSystem *fs, char *name, char *data, int size) {
    int i;

    for (i = 0; i < fs->num_files; i++) {
        if (strcmp(fs->files[i].name, name) == 0) {
            if (size > fs->files[i].size) {
                printf("Error: File too large\n");
                return;
            }

            strcpy(fs->files[i].data, data);
            return;
        }
    }

    printf("Error: File not found\n");
}

void read_file(FileSystem *fs, char *name) {
    int i;

    for (i = 0; i < fs->num_files; i++) {
        if (strcmp(fs->files[i].name, name) == 0) {
            printf("%s\n", fs->files[i].data);
            return;
        }
    }

    printf("Error: File not found\n");
}

void list_files(FileSystem *fs) {
    int i;

    printf("Files:\n");
    for (i = 0; i < fs->num_files; i++) {
        printf("  %s (%d bytes)\n", fs->files[i].name, fs->files[i].size);
    }
}