//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define MAX_FILE_NAME_LENGTH 20
#define MAX_FILE_SIZE 1024 * 1024 // 1 MB

typedef struct {
    char name[MAX_FILE_NAME_LENGTH];
    int size;
    int is_deleted;
} File;

File files[MAX_FILES];
int num_files;

int compare_names(const void* a, const void* b) {
    const char* name_a = *(const char**)a;
    const char* name_b = *(const char**)b;
    return strcmp(name_a, name_b);
}

void sort_files() {
    qsort(files, num_files, sizeof(File), compare_names);
}

void create_file(const char* name, int size) {
    if (num_files >= MAX_FILES) {
        printf("Error: maximum number of files reached\n");
        return;
    }

    int i;
    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0) {
            printf("Error: file already exists\n");
            return;
        }
    }

    strcpy(files[num_files].name, name);
    files[num_files].size = size;
    files[num_files].is_deleted = 0;

    num_files++;
    sort_files();
}

void delete_file(const char* name) {
    int i;
    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0) {
            files[i].is_deleted = 1;
            printf("File '%s' deleted\n", name);
            break;
        }
    }
}

void list_files() {
    printf("Files:\n");
    for (int i = 0; i < num_files; i++) {
        if (!files[i].is_deleted) {
            printf("%s (%d bytes)\n", files[i].name, files[i].size);
        }
    }
}

int main() {
    num_files = 0;

    create_file("test.txt", 1024);
    create_file("test2.txt", 2048);

    list_files();

    delete_file("test.txt");

    list_files();

    return 0;
}