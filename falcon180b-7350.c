//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_FILES 10000
#define MAX_FILE_SIZE 10000
#define NUM_DIRECTORIES 1000
#define MAX_DIR_SIZE 100

typedef struct {
    char name[MAX_FILE_SIZE];
    int size;
    time_t creation_time;
} File;

typedef struct {
    char name[MAX_DIR_SIZE];
    int num_files;
    File *files[NUM_FILES];
} Directory;

void create_file(File *file, char *name, int size) {
    strcpy(file->name, name);
    file->size = size;
    file->creation_time = time(NULL);
}

void create_directory(Directory *dir, char *name) {
    strcpy(dir->name, name);
    dir->num_files = 0;
    for (int i = 0; i < NUM_FILES; i++) {
        dir->files[i] = NULL;
    }
}

int add_file_to_directory(Directory *dir, File *file) {
    if (dir->num_files >= NUM_FILES) {
        return -1;
    }
    dir->files[dir->num_files++] = file;
    return 0;
}

int main() {
    srand(time(NULL));

    Directory root_dir;
    create_directory(&root_dir, "/");

    for (int i = 0; i < NUM_FILES; i++) {
        File file;
        char name[MAX_FILE_SIZE];
        sprintf(name, "file_%d.txt", i);
        create_file(&file, name, rand() % MAX_FILE_SIZE + 1);
        int dir_index = rand() % NUM_DIRECTORIES;
        Directory *dir = &root_dir.files[dir_index];
        int ret = add_file_to_directory(dir, &file);
        if (ret!= 0) {
            printf("Error: Failed to add file to directory.\n");
        }
    }

    return 0;
}