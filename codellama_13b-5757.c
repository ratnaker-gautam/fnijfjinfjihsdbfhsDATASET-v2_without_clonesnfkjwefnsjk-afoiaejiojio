//Code Llama-13B DATASET v1.0 Category: File system simulation ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILE_NAME_LEN 256
#define MAX_FILE_SIZE 1024

typedef struct {
    char name[MAX_FILE_NAME_LEN];
    char data[MAX_FILE_SIZE];
} file_t;

typedef struct {
    file_t *files;
    int num_files;
} file_system_t;

void init_file_system(file_system_t *fs) {
    fs->num_files = 0;
    fs->files = (file_t *)malloc(sizeof(file_t) * 100);
    if (fs->files == NULL) {
        printf("Error: unable to allocate memory for file system\n");
        exit(1);
    }
}

void create_file(file_system_t *fs, char *name, char *data) {
    if (fs->num_files >= 100) {
        printf("Error: file system is full\n");
        return;
    }
    file_t *file = &fs->files[fs->num_files++];
    strcpy(file->name, name);
    strcpy(file->data, data);
}

void delete_file(file_system_t *fs, char *name) {
    for (int i = 0; i < fs->num_files; i++) {
        if (strcmp(fs->files[i].name, name) == 0) {
            fs->num_files--;
            for (int j = i; j < fs->num_files; j++) {
                fs->files[j] = fs->files[j + 1];
            }
            return;
        }
    }
    printf("Error: file not found\n");
}

void read_file(file_system_t *fs, char *name) {
    for (int i = 0; i < fs->num_files; i++) {
        if (strcmp(fs->files[i].name, name) == 0) {
            printf("%s\n", fs->files[i].data);
            return;
        }
    }
    printf("Error: file not found\n");
}

void write_file(file_system_t *fs, char *name, char *data) {
    for (int i = 0; i < fs->num_files; i++) {
        if (strcmp(fs->files[i].name, name) == 0) {
            strcpy(fs->files[i].data, data);
            return;
        }
    }
    printf("Error: file not found\n");
}

int main() {
    file_system_t fs;
    init_file_system(&fs);

    create_file(&fs, "hello.txt", "Hello, world!");
    create_file(&fs, "goodbye.txt", "Goodbye, world!");

    read_file(&fs, "hello.txt");
    read_file(&fs, "goodbye.txt");

    write_file(&fs, "hello.txt", "Hello, universe!");
    read_file(&fs, "hello.txt");

    delete_file(&fs, "goodbye.txt");
    read_file(&fs, "goodbye.txt");

    return 0;
}