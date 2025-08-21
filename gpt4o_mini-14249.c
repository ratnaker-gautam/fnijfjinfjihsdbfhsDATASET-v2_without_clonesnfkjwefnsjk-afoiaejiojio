//GPT-4o-mini DATASET v1.0 Category: File system simulation ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 10
#define FILENAME_LENGTH 20
#define CONTENT_LENGTH 100

typedef struct {
    char name[FILENAME_LENGTH];
    char content[CONTENT_LENGTH];
    int is_used;
} File;

File file_system[MAX_FILES];

// Initialize the file system
void initialize_file_system() {
    for (int i = 0; i < MAX_FILES; i++) {
        file_system[i].is_used = 0;
    }
}

// Create a file
void create_file(const char *name) {
    for (int i = 0; i < MAX_FILES; i++) {
        if (!file_system[i].is_used) {
            strcpy(file_system[i].name, name);
            file_system[i].is_used = 1;
            printf("File '%s' created successfully.\n", name);
            return;
        }
    }
    printf("Error: File system is full. Cannot create new file.\n");
}

// Write to a file
void write_to_file(const char *name, const char *content) {
    for (int i = 0; i < MAX_FILES; i++) {
        if (file_system[i].is_used && strcmp(file_system[i].name, name) == 0) {
            strncpy(file_system[i].content, content, CONTENT_LENGTH);
            printf("Data written to file '%s'.\n", name);
            return;
        }
    }
    printf("Error: File '%s' not found.\n", name);
}

// Read from a file
void read_file(const char *name) {
    for (int i = 0; i < MAX_FILES; i++) {
        if (file_system[i].is_used && strcmp(file_system[i].name, name) == 0) {
            printf("Reading from file '%s': %s\n", name, file_system[i].content);
            return;
        }
    }
    printf("Error: File '%s' not found.\n", name);
}

// Delete a file
void delete_file(const char *name) {
    for (int i = 0; i < MAX_FILES; i++) {
        if (file_system[i].is_used && strcmp(file_system[i].name, name) == 0) {
            file_system[i].is_used = 0;
            printf("File '%s' deleted successfully.\n", name);
            return;
        }
    }
    printf("Error: File '%s' not found.\n", name);
}

// List all files
void list_files() {
    printf("Files in the system:\n");
    for (int i = 0; i < MAX_FILES; i++) {
        if (file_system[i].is_used) {
            printf("- %s\n", file_system[i].name);
        }
    }
}

// Main function
int main() {
    initialize_file_system();
    int choice;
    char name[FILENAME_LENGTH];
    char content[CONTENT_LENGTH];

    do {
        printf("\nFile System Simulation Menu:\n");
        printf("1. Create File\n");
        printf("2. Write to File\n");
        printf("3. Read File\n");
        printf("4. Delete File\n");
        printf("5. List Files\n");
        printf("6. Exit\n");
        printf("Choose an option: ");
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                printf("Enter file name to create: ");
                scanf("%s", name);
                create_file(name);
                break;
            case 2:
                printf("Enter file name to write to: ");
                scanf("%s", name);
                printf("Enter content to write: ");
                scanf(" %[^\n]", content);
                write_to_file(name, content);
                break;
            case 3:
                printf("Enter file name to read: ");
                scanf("%s", name);
                read_file(name);
                break;
            case 4:
                printf("Enter file name to delete: ");
                scanf("%s", name);
                delete_file(name);
                break;
            case 5:
                list_files();
                break;
            case 6:
                printf("Exiting file system simulation. Goodbye!\n");
                break;
            default:
                printf("Invalid option! Please try again.\n");
        }
    } while (choice != 6);

    return 0;
}