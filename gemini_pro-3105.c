//GEMINI-pro DATASET v1.0 Category: File system simulation ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_FILES 100
#define MAX_FILE_SIZE 100000
#define MAX_LINE_LENGTH 1024

typedef struct {
    char name[MAX_LINE_LENGTH];
    int size;
    time_t modified;
} file_t;

typedef struct {
    char name[MAX_LINE_LENGTH];
    file_t files[MAX_FILES];
    int num_files;
} directory_t;

directory_t root;

void init_root() {
    strcpy(root.name, "/");
    root.num_files = 0;
}

void create_file(char *name, int size) {
    if (root.num_files == MAX_FILES) {
        printf("Error: Too many files in root directory.\n");
        return;
    }

    file_t new_file;
    strcpy(new_file.name, name);
    new_file.size = size;
    new_file.modified = time(NULL);

    root.files[root.num_files] = new_file;
    root.num_files++;
}

void delete_file(char *name) {
    int i;

    for (i = 0; i < root.num_files; i++) {
        if (strcmp(root.files[i].name, name) == 0) {
            break;
        }
    }

    if (i == root.num_files) {
        printf("Error: File not found.\n");
        return;
    }

    for (i; i < root.num_files - 1; i++) {
        root.files[i] = root.files[i + 1];
    }

    root.num_files--;
}

void list_files() {
    int i;

    printf("Files in root directory:\n");
    for (i = 0; i < root.num_files; i++) {
        printf("  %s (%d bytes, modified %s)\n", root.files[i].name, root.files[i].size, ctime(&root.files[i].modified));
    }
}

int main() {
    init_root();

    create_file("myfile.txt", 1000);
    create_file("anotherfile.txt", 2000);
    create_file("evenmorefiles.txt", 3000);

    list_files();

    delete_file("anotherfile.txt");

    list_files();

    return 0;
}