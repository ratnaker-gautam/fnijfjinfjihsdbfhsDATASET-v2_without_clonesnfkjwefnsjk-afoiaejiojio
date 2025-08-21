//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define MAX_FILENAME_LENGTH 50
#define MAX_FILE_SIZE 100

// Structure for a file
typedef struct {
    char filename[MAX_FILENAME_LENGTH];
    int size;
    char content[MAX_FILE_SIZE];
} File;

int num_files = 0;
File files[MAX_FILES];

// Function to create a new file
void create_file(char* filename, int size, char* content) {
    if (num_files >= MAX_FILES) {
        printf("Error: Maximum number of files reached.\n");
        return;
    }
    
    strcpy(files[num_files].filename, filename);
    files[num_files].size = size;
    strncpy(files[num_files].content, content, MAX_FILE_SIZE);
    num_files++;
}

// Function to read a file
void read_file(char* filename) {
    int i;
    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].filename, filename) == 0) {
            printf("Filename: %s\n", files[i].filename);
            printf("Size: %d\n", files[i].size);
            printf("Content:\n%s\n", files[i].content);
            return;
        }
    }
    printf("File not found.\n");
}

// Function to delete a file
void delete_file(char* filename) {
    int i;
    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].filename, filename) == 0) {
            memset(&files[i], 0, sizeof(File));
            num_files--;
            return;
        }
    }
    printf("File not found.\n");
}

int main() {
    create_file("test.txt", 10, "Hello World!");
    read_file("test.txt");
    delete_file("test.txt");
    return 0;
}