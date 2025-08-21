//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 100
#define MAX_FILES 10

typedef struct {
    char name[MAX_SIZE];
    int size;
} file_t;

typedef struct {
    file_t files[MAX_FILES];
    int num_files;
} directory_t;

void create_file(file_t* file, char* name, int size) {
    strcpy(file->name, name);
    file->size = size;
}

void create_directory(directory_t* dir) {
    memset(dir->files, 0, sizeof(file_t) * MAX_FILES);
    dir->num_files = 0;
}

void add_file_to_directory(directory_t* dir, file_t* file) {
    if (dir->num_files >= MAX_FILES) {
        printf("Directory is full.\n");
        return;
    }

    dir->files[dir->num_files] = *file;
    dir->num_files++;
}

void list_files_in_directory(directory_t* dir) {
    if (dir->num_files == 0) {
        printf("Directory is empty.\n");
        return;
    }

    printf("Files in directory:\n");
    for (int i = 0; i < dir->num_files; i++) {
        printf("%s (%d bytes)\n", dir->files[i].name, dir->files[i].size);
    }
}

int main() {
    directory_t romeo_dir, juliet_dir;

    create_directory(&romeo_dir);
    create_directory(&juliet_dir);

    file_t love_letter;
    create_file(&love_letter, "love_letter.txt", 1024);

    add_file_to_directory(&romeo_dir, &love_letter);

    list_files_in_directory(&romeo_dir);

    return 0;
}