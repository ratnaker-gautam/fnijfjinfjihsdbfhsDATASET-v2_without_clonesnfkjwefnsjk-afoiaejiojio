//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define MAX_FILE_NAME_LEN 50
#define MAX_FILE_CONTENT_LEN 1024

typedef struct {
    char name[MAX_FILE_NAME_LEN];
    char content[MAX_FILE_CONTENT_LEN];
    int size;
} File;

File files[MAX_FILES];
int num_files = 0;

void create_file(char *name, char *content, int size) {
    strcpy(files[num_files].name, name);
    strcpy(files[num_files].content, content);
    files[num_files].size = size;
    num_files++;
}

void delete_file(char *name) {
    int i;
    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0) {
            num_files--;
            memmove(&files[i], &files[i + 1], sizeof(File) * (num_files - i - 1));
            break;
        }
    }
}

void rename_file(char *old_name, char *new_name) {
    int i;
    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, old_name) == 0) {
            strcpy(files[i].name, new_name);
            break;
        }
    }
}

void print_files() {
    int i;
    for (i = 0; i < num_files; i++) {
        printf("%s (%d bytes)\n", files[i].name, files[i].size);
    }
}

int main() {
    create_file("file1.txt", "Hello, world!", 13);
    create_file("file2.txt", "This is a test.", 16);
    print_files();

    rename_file("file1.txt", "new_file.txt");
    print_files();

    delete_file("file2.txt");
    print_files();

    return 0;
}