//GPT-4o-mini DATASET v1.0 Category: File system simulation ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_FILES 100
#define FILENAME_LENGTH 50

// Structure to represent a file
typedef struct {
    char name[FILENAME_LENGTH];
    int size;
    bool is_in_use;
} File;

// Global array to represent the file system
File file_system[MAX_FILES];

// Function prototypes
void initialize_file_system();
void create_file();
void delete_file();
void display_files();
int find_file(const char *name);

int main() {
    int choice;

    initialize_file_system();

    while (true) {
        printf("=== Simple File System ===\n");
        printf("1. Create File\n");
        printf("2. Delete File\n");
        printf("3. Display Files\n");
        printf("4. Exit\n");
        printf("Choose an option: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                create_file();
                break;
            case 2:
                delete_file();
                break;
            case 3:
                display_files();
                break;
            case 4:
                printf("Exiting...\n");
                return 0;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }

    return 0;
}

void initialize_file_system() {
    for (int i = 0; i < MAX_FILES; i++) {
        file_system[i].is_in_use = false;
    }
}

void create_file() {
    char name[FILENAME_LENGTH];
    int size;

    printf("Enter file name: ");
    scanf("%s", name);
    printf("Enter file size (in KB): ");
    scanf("%d", &size);

    int index = find_file(name);
    if (index != -1) {
        printf("Error: File '%s' already exists!\n", name);
        return;
    }

    for (int i = 0; i < MAX_FILES; i++) {
        if (!file_system[i].is_in_use) {
            strncpy(file_system[i].name, name, FILENAME_LENGTH);
            file_system[i].size = size;
            file_system[i].is_in_use = true;
            printf("File '%s' created successfully with size %d KB.\n", name, size);
            return;
        }
    }
    printf("Error: File system full! Cannot create new files.\n");
}

void delete_file() {
    char name[FILENAME_LENGTH];
    printf("Enter file name to delete: ");
    scanf("%s", name);

    int index = find_file(name);
    if (index == -1) {
        printf("Error: File '%s' not found.\n", name);
    } else {
        file_system[index].is_in_use = false;
        printf("File '%s' deleted successfully.\n", name);
    }
}

void display_files() {
    printf("=== List of Files ===\n");
    for (int i = 0; i < MAX_FILES; i++) {
        if (file_system[i].is_in_use) {
            printf("File Name: %s, Size: %d KB\n", file_system[i].name, file_system[i].size);
        }
    }
}

int find_file(const char *name) {
    for (int i = 0; i < MAX_FILES; i++) {
        if (file_system[i].is_in_use && strcmp(file_system[i].name, name) == 0) {
            return i; // File found
        }
    }
    return -1; // File not found
}