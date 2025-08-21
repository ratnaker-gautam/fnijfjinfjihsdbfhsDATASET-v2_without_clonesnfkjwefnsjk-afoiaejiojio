//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define MAX_FILE_NAME 100
#define MAX_FILE_SIZE 1000
#define MAX_DIR_NAME 100

typedef struct {
    char name[MAX_FILE_NAME];
    char *content;
    int size;
} file_t;

typedef struct {
    char name[MAX_DIR_NAME];
    int num_files;
    file_t files[MAX_FILES];
} dir_t;

void create_file(file_t *file, char *content, int size) {
    strcpy(file->name, "file");
    file->content = (char *)malloc(size * sizeof(char));
    strcpy(file->content, content);
    file->size = size;
}

void create_dir(dir_t *dir) {
    strcpy(dir->name, "dir");
    dir->num_files = 0;
}

void add_file_to_dir(dir_t *dir, file_t *file) {
    dir->files[dir->num_files++] = *file;
}

void print_file_content(file_t *file) {
    printf("%s:\n%s\n", file->name, file->content);
}

void print_dir_content(dir_t *dir) {
    printf("Directory %s:\n", dir->name);
    for (int i = 0; i < dir->num_files; i++) {
        file_t *file = &dir->files[i];
        print_file_content(file);
    }
}

int main() {
    file_t file1, file2;
    dir_t dir1, dir2;

    create_file(&file1, "Hello, world!", 13);
    create_file(&file2, "This is a test.", 14);

    create_dir(&dir1);
    add_file_to_dir(&dir1, &file1);
    add_file_to_dir(&dir1, &file2);

    print_dir_content(&dir1);

    return 0;
}