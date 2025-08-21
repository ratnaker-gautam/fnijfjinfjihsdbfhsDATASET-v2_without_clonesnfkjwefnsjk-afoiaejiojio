//GPT-4o-mini DATASET v1.0 Category: File system simulation ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 10
#define MAX_FILENAME_LENGTH 30

typedef struct {
    char name[MAX_FILENAME_LENGTH];
    char content[256];
    int is_used;
} File;

File filesystem[MAX_FILES];

void init_filesystem() {
    for (int i = 0; i < MAX_FILES; i++) {
        filesystem[i].is_used = 0; // Mark file as unused
    }
}

void create_file() {
    char filename[MAX_FILENAME_LENGTH];
    printf("Enter filename: ");
    scanf("%s", filename);

    for (int i = 0; i < MAX_FILES; i++) {
        if (!filesystem[i].is_used) { // Find the first available slot
            strncpy(filesystem[i].name, filename, MAX_FILENAME_LENGTH);
            printf("Enter file content: ");
            getchar(); // Clear newline from input buffer
            fgets(filesystem[i].content, sizeof(filesystem[i].content), stdin);
            filesystem[i].is_used = 1; // Mark file as used
            printf("File '%s' created successfully.\n", filename);
            return;
        }
    }
    printf("Error: File creation failed. Maximum files reached.\n");
}

void list_files() {
    printf("Listing files:\n");
    for (int i = 0; i < MAX_FILES; i++) {
        if (filesystem[i].is_used) {
            printf("- %s\n", filesystem[i].name);
        }
    }
}

void read_file() {
    char filename[MAX_FILENAME_LENGTH];
    printf("Enter filename to read: ");
    scanf("%s", filename);
    
    for (int i = 0; i < MAX_FILES; i++) {
        if (filesystem[i].is_used && strcmp(filesystem[i].name, filename) == 0) {
            printf("Content of '%s':\n%s\n", filename, filesystem[i].content);
            return;
        }
    }
    printf("Error: File '%s' not found.\n", filename);
}

void delete_file() {
    char filename[MAX_FILENAME_LENGTH];
    printf("Enter filename to delete: ");
    scanf("%s", filename);
    
    for (int i = 0; i < MAX_FILES; i++) {
        if (filesystem[i].is_used && strcmp(filesystem[i].name, filename) == 0) {
            filesystem[i].is_used = 0; // Mark file as unused
            printf("File '%s' deleted successfully.\n", filename);
            return;
        }
    }
    printf("Error: File '%s' not found.\n", filename);
}

void show_menu() {
    printf("\nFile System Simulation Menu:\n");
    printf("1. Create File\n");
    printf("2. List Files\n");
    printf("3. Read File\n");
    printf("4. Delete File\n");
    printf("5. Exit\n");
    printf("Choose an option: ");
}

int main() {
    int choice;
    init_filesystem();
    
    while (1) {
        show_menu();
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                create_file();
                break;
            case 2:
                list_files();
                break;
            case 3:
                read_file();
                break;
            case 4:
                delete_file();
                break;
            case 5:
                printf("Exiting the file system simulation.\n");
                exit(0);
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }

    return 0;
}