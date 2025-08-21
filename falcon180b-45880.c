//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILE_NAME_LEN 64
#define MAX_FILE_CONTENTS_LEN 1024

typedef struct {
    char name[MAX_FILE_NAME_LEN];
    char contents[MAX_FILE_CONTENTS_LEN];
} File;

int create_file(File *file, const char *name) {
    strncpy(file->name, name, MAX_FILE_NAME_LEN);
    file->contents[0] = '\0';
    return 0;
}

int delete_file(File *file) {
    strcpy(file->name, "");
    strcpy(file->contents, "");
    return 0;
}

int rename_file(File *file, const char *new_name) {
    strncpy(file->name, new_name, MAX_FILE_NAME_LEN);
    return 0;
}

int write_to_file(File *file, const char *contents) {
    strncpy(file->contents, contents, MAX_FILE_CONTENTS_LEN);
    return 0;
}

int read_from_file(File *file, char *buffer, int max_len) {
    strncpy(buffer, file->contents, max_len);
    return strlen(buffer);
}

int main() {
    File my_file;
    char buffer[MAX_FILE_CONTENTS_LEN];

    create_file(&my_file, "my_file.txt");
    write_to_file(&my_file, "Hello, world!");
    int len = read_from_file(&my_file, buffer, MAX_FILE_CONTENTS_LEN);
    printf("File contents: %s\n", buffer);

    rename_file(&my_file, "new_file.txt");
    len = read_from_file(&my_file, buffer, MAX_FILE_CONTENTS_LEN);
    printf("File contents: %s\n", buffer);

    delete_file(&my_file);
    len = read_from_file(&my_file, buffer, MAX_FILE_CONTENTS_LEN);
    printf("File contents: %s\n", buffer);

    return 0;
}