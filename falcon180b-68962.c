//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_FILE_NAME_LEN 100
#define MAX_FILE_CONTENT_LEN 1000

typedef struct {
    char file_name[MAX_FILE_NAME_LEN];
    char file_content[MAX_FILE_CONTENT_LEN];
    int file_size;
} File;

void create_file(File* file, char* file_name, char* file_content) {
    strcpy(file->file_name, file_name);
    strcpy(file->file_content, file_content);
    file->file_size = strlen(file_content);
}

void delete_file(File* file) {
    memset(file, 0, sizeof(File));
}

void rename_file(File* file, char* new_file_name) {
    strcpy(file->file_name, new_file_name);
}

void print_file_content(File* file) {
    printf("File Content:\n%s\n", file->file_content);
}

int main() {
    // Initialize file system
    File file_system[10];
    memset(file_system, 0, sizeof(file_system));

    // Create a file
    File* new_file = &file_system[0];
    create_file(new_file, "knight.txt", "Sir Lancelot rides into battle.");

    // Print file content
    print_file_content(new_file);

    // Rename file
    rename_file(new_file, "sir_lancelot.txt");

    // Print file content again
    print_file_content(new_file);

    // Delete file
    delete_file(new_file);

    // Print file content again (should be empty)
    print_file_content(new_file);

    return 0;
}