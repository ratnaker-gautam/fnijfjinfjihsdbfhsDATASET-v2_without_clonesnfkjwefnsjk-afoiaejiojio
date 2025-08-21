//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define MAX_FILE_NAME_LEN 50

// Define the file system structure
typedef struct {
    char file_name[MAX_FILE_NAME_LEN];
    int file_size;
    int is_deleted;
} File;

File file_system[MAX_FILES];

// Initialize the file system
void init_file_system() {
    int i;
    for (i = 0; i < MAX_FILES; i++) {
        strcpy(file_system[i].file_name, "");
        file_system[i].file_size = 0;
        file_system[i].is_deleted = 0;
    }
}

// Create a new file in the file system
void create_file(char *file_name, int file_size) {
    int i;
    for (i = 0; i < MAX_FILES; i++) {
        if (file_system[i].is_deleted == 1) {
            strcpy(file_system[i].file_name, file_name);
            file_system[i].file_size = file_size;
            file_system[i].is_deleted = 0;
            return;
        }
    }
    printf("File system is full.\n");
}

// Delete a file from the file system
void delete_file(char *file_name) {
    int i;
    for (i = 0; i < MAX_FILES; i++) {
        if (strcmp(file_system[i].file_name, file_name) == 0) {
            file_system[i].is_deleted = 1;
            return;
        }
    }
    printf("File not found.\n");
}

// Display the contents of the file system
void display_file_system() {
    int i;
    printf("File Name\tFile Size\tIs Deleted?\n");
    for (i = 0; i < MAX_FILES; i++) {
        if (file_system[i].is_deleted == 0) {
            printf("%s\t%d\tNo\n", file_system[i].file_name, file_system[i].file_size);
        }
    }
}

// Main function
int main() {
    init_file_system();
    create_file("test.txt", 100);
    delete_file("test.txt");
    display_file_system();
    return 0;
}