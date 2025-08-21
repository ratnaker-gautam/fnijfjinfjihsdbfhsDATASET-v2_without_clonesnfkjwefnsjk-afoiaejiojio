//GPT-4o-mini DATASET v1.0 Category: File system simulation ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define FILENAME_LENGTH 50

typedef struct {
    char name[FILENAME_LENGTH];
    int size;
    int is_directory;
} File;

typedef struct {
    char name[FILENAME_LENGTH];
    File files[MAX_FILES];
    int file_count;
} Directory;

Directory current_directory;

void initialize_directory(const char *name) {
    strcpy(current_directory.name, name);
    current_directory.file_count = 0;
}

void create_file(const char *name, int size) {
    if (current_directory.file_count >= MAX_FILES) {
        printf("Error: Maximum file limit reached in directory '%s'.\n", current_directory.name);
        return;
    }
    
    File new_file;
    strcpy(new_file.name, name);
    new_file.size = size;
    new_file.is_directory = 0; // Not a directory
    
    current_directory.files[current_directory.file_count++] = new_file;
    printf("File '%s' of size %d created in directory '%s'.\n", name, size, current_directory.name);
}

void create_directory(const char *name) {
    if (current_directory.file_count >= MAX_FILES) {
        printf("Error: Maximum file limit reached in directory '%s'.\n", current_directory.name);
        return;
    }

    File new_directory;
    strcpy(new_directory.name, name);
    new_directory.size = 0; // Size is 0 for directories
    new_directory.is_directory = 1; // It's a directory
    
    current_directory.files[current_directory.file_count++] = new_directory;
    printf("Directory '%s' created in directory '%s'.\n", name, current_directory.name);
}

void list_files() {
    printf("Listing files in directory '%s':\n", current_directory.name);
    for (int i = 0; i < current_directory.file_count; i++) {
        printf("- %s (%s, %d bytes)\n", current_directory.files[i].name, 
               current_directory.files[i].is_directory ? "Directory" : "File", 
               current_directory.files[i].size);
    }
}

void delete_file(const char *name) {
    int found = 0;
    for (int i = 0; i < current_directory.file_count; i++) {
        if (strcmp(current_directory.files[i].name, name) == 0 && !current_directory.files[i].is_directory) {
            printf("Deleting file '%s' from directory '%s'.\n", name, current_directory.name);
            for (int j = i; j < current_directory.file_count - 1; j++) {
                current_directory.files[j] = current_directory.files[j + 1];
            }
            current_directory.file_count--;
            found = 1;
            break;
        }
    }
    if (!found) {
        printf("File '%s' not found in directory '%s'.\n", name, current_directory.name);
    }
}

void navigate_to(const char *name) {
    printf("Navigating to '%s'...\n", name);
    // For simplicity's sake, let's just simulate the navigation
    initialize_directory(name);
}

void display_menu() {
    printf("\n--- File System Simulation Menu ---\n");
    printf("1. Create File\n");
    printf("2. Create Directory\n");
    printf("3. List Files\n");
    printf("4. Delete File\n");
    printf("5. Navigate to Directory\n");
    printf("6. Exit\n");
    printf("-----------------------------------\n");
}

int main() {
    initialize_directory("root"); // Starting in root directory
    
    int choice;
    char name[FILENAME_LENGTH];
    int size;

    while (1) {
        display_menu();
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter file name: ");
                scanf("%s", name);
                printf("Enter file size (in bytes): ");
                scanf("%d", &size);
                create_file(name, size);
                break;
            case 2:
                printf("Enter directory name: ");
                scanf("%s", name);
                create_directory(name);
                break;
            case 3:
                list_files();
                break;
            case 4:
                printf("Enter file name to delete: ");
                scanf("%s", name);
                delete_file(name);
                break;
            case 5:
                printf("Enter directory name to navigate: ");
                scanf("%s", name);
                navigate_to(name);
                break;
            case 6:
                printf("Exiting the file system simulation. Goodbye!\n");
                exit(0);
            default:
                printf("Invalid choice! Please try again.\n");
        }
    }

    return 0;
}