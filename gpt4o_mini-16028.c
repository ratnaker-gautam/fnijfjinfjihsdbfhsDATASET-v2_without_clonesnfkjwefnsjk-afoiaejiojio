//GPT-4o-mini DATASET v1.0 Category: File system simulation ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define FILENAME_LENGTH 50

typedef struct {
    char name[FILENAME_LENGTH];
    int size; // Size in bytes
    int is_used; // Indicates if the file slot is in use
} File;

typedef struct {
    File files[MAX_FILES];
    int file_count;
} FileSystem;

FileSystem fs;

// Function to initialize the file system
void init_file_system() {
    fs.file_count = 0;
    for (int i = 0; i < MAX_FILES; i++) {
        fs.files[i].is_used = 0;
    }
}

// Function to create a file
void create_file(const char *name, int size) {
    if (fs.file_count >= MAX_FILES) {
        printf("Error: Maximum file limit reached!\n");
        return;
    }

    // Check if file with same name already exists
    for (int i = 0; i < fs.file_count; i++) {
        if (strcmp(fs.files[i].name, name) == 0) {
            printf("Error: File '%s' already exists!\n", name);
            return;
        }
    }

    // Create new file
    strcpy(fs.files[fs.file_count].name, name);
    fs.files[fs.file_count].size = size;
    fs.files[fs.file_count].is_used = 1;
    fs.file_count++;
    printf("File '%s' created successfully with size %d bytes.\n", name, size);
}

// Function to delete a file
void delete_file(const char *name) {
    for (int i = 0; i < fs.file_count; i++) {
        if (strcmp(fs.files[i].name, name) == 0 && fs.files[i].is_used) {
            fs.files[i].is_used = 0;
            printf("File '%s' deleted successfully.\n", name);
            return;
        }
    }
    printf("Error: File '%s' not found!\n", name);
}

// Function to list all files
void list_files() {
    printf("List of files:\n");
    for (int i = 0; i < fs.file_count; i++) {
        if (fs.files[i].is_used) {
            printf("File Name: %s, Size: %d bytes\n", fs.files[i].name, fs.files[i].size);
        }
    }
    printf("Total Files: %d\n", fs.file_count);
}

// Function to display the menu and handle user input
void display_menu() {
    int choice;
    char name[FILENAME_LENGTH];
    int size;

    while (1) {
        printf("\nSimple File System Menu:\n");
        printf("1. Create File\n");
        printf("2. Delete File\n");
        printf("3. List Files\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter file name (up to %d characters): ", FILENAME_LENGTH - 1);
                scanf("%s", name);
                printf("Enter file size (in bytes): ");
                scanf("%d", &size);
                create_file(name, size);
                break;
            case 2:
                printf("Enter file name to delete: ");
                scanf("%s", name);
                delete_file(name);
                break;
            case 3:
                list_files();
                break;
            case 4:
                printf("Exiting the program.\n");
                exit(0);
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }
}

int main() {
    init_file_system();
    display_menu();
    return 0;
}