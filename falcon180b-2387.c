//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: expert-level
/* C File System Simulation Example Program */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define MAX_FILE_NAME_LENGTH 50

typedef struct {
    char file_name[MAX_FILE_NAME_LENGTH];
    int file_size;
    char file_content[MAX_FILE_NAME_LENGTH];
} file_t;

file_t files[MAX_FILES];
int num_files = 0;

void create_file(char* file_name, int file_size, char* file_content) {
    if (num_files >= MAX_FILES) {
        printf("Error: Maximum number of files reached.\n");
        return;
    }

    strncpy(files[num_files].file_name, file_name, MAX_FILE_NAME_LENGTH);
    files[num_files].file_size = file_size;
    strncpy(files[num_files].file_content, file_content, MAX_FILE_NAME_LENGTH);

    num_files++;
}

void delete_file(char* file_name) {
    int i;

    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].file_name, file_name) == 0) {
            memset(&files[i], 0, sizeof(file_t));
            printf("File %s deleted successfully.\n", file_name);
            return;
        }
    }

    printf("Error: File not found.\n");
}

void read_file(char* file_name) {
    int i;

    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].file_name, file_name) == 0) {
            printf("File content: %s\n", files[i].file_content);
            return;
        }
    }

    printf("Error: File not found.\n");
}

void write_file(char* file_name, char* file_content) {
    int i;

    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].file_name, file_name) == 0) {
            strncpy(files[i].file_content, file_content, MAX_FILE_NAME_LENGTH);
            printf("File updated successfully.\n");
            return;
        }
    }

    printf("Error: File not found.\n");
}

int main() {
    create_file("test.txt", 10, "Hello World!");
    read_file("test.txt");
    write_file("test.txt", "Hello C Programming!");
    read_file("test.txt");
    delete_file("test.txt");
    read_file("test.txt");

    return 0;
}