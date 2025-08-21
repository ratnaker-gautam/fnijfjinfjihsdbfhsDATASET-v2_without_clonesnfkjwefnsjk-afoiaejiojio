//GPT-4o-mini DATASET v1.0 Category: File system simulation ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define MAX_FILENAME 50

typedef struct {
    char name[MAX_FILENAME];
    int size; // in bytes
    int is_directory; // 0 for file, 1 for directory
} File;

typedef struct {
    char name[MAX_FILENAME];
    File files[MAX_FILES];
    int file_count;
} Directory;

Directory root;

void init_filesystem() {
    strcpy(root.name, "root");
    root.file_count = 0;
}

void create_file(const char* filename, int size) {
    if (root.file_count >= MAX_FILES) {
        printf("Filesystem is full! Cannot create new file.\n");
        return;
    }

    strcpy(root.files[root.file_count].name, filename);
    root.files[root.file_count].size = size;
    root.files[root.file_count].is_directory = 0;
    root.file_count++;
    printf("File '%s' of size %d bytes created.\n", filename, size);
}

void create_directory(const char* dirname) {
    if (root.file_count >= MAX_FILES) {
        printf("Filesystem is full! Cannot create new directory.\n");
        return;
    }

    strcpy(root.files[root.file_count].name, dirname);
    root.files[root.file_count].is_directory = 1;
    root.files[root.file_count].size = 0; // Directories don't have size
    root.file_count++;
    printf("Directory '%s' created.\n", dirname);
}

void list_files() {
    printf("Listing files in directory '%s':\n", root.name);
    for (int i = 0; i < root.file_count; i++) {
        if (root.files[i].is_directory) {
            printf("[DIR] %s\n", root.files[i].name);
        } else {
            printf("[FILE] %s (%d bytes)\n", root.files[i].name, root.files[i].size);
        }
    }
}

void delete_file(const char* filename) {
    int found = 0;
    for (int i = 0; i < root.file_count; i++) {
        if (strcmp(root.files[i].name, filename) == 0) {
            found = 1;
            for (int j = i; j < root.file_count - 1; j++) {
                root.files[j] = root.files[j + 1];
            }
            root.file_count--;
            printf("File '%s' deleted.\n", filename);
            break;
        }
    }
    if (!found) {
        printf("File '%s' not found.\n", filename);
    }
}

void delete_directory(const char* dirname) {
    int found = 0;
    for (int i = 0; i < root.file_count; i++) {
        if (strcmp(root.files[i].name, dirname) == 0 && root.files[i].is_directory) {
            found = 1;
            for (int j = i; j < root.file_count - 1; j++) {
                root.files[j] = root.files[j + 1];
            }
            root.file_count--;
            printf("Directory '%s' deleted.\n", dirname);
            break;
        }
    }
    if (!found) {
        printf("Directory '%s' not found.\n", dirname);
    }
}

void simulate_filesystem_operations() {
    create_directory("Documents");
    create_file("file1.txt", 1500);
    create_file("file2.txt", 2500);
    create_directory("Pictures");
    create_file("file3.png", 500);
    list_files();
    delete_file("file2.txt");
    delete_directory("Pictures");
    list_files();
}

int main() {
    init_filesystem();
    simulate_filesystem_operations();
    return 0;
}