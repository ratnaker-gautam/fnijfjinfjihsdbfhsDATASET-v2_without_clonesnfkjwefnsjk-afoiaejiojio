//GPT-4o-mini DATASET v1.0 Category: File system simulation ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 10
#define MAX_FILENAME_LENGTH 20
#define MAX_FILE_CONTENT 100

typedef struct {
    char name[MAX_FILENAME_LENGTH];
    char content[MAX_FILE_CONTENT];
    int is_present;
} File;

File file_system[MAX_FILES];

void initialize_file_system() {
    for (int i = 0; i < MAX_FILES; i++) {
        file_system[i].is_present = 0; // Mark all files as empty initially
    }
}

void create_file(const char *name, const char *content) {
    for (int i = 0; i < MAX_FILES; i++) {
        if (!file_system[i].is_present) {
            strncpy(file_system[i].name, name, MAX_FILENAME_LENGTH);
            strncpy(file_system[i].content, content, MAX_FILE_CONTENT);
            file_system[i].is_present = 1;
            printf("File '%s' created successfully!\n", name);
            return;
        }
    }
    printf("Error: File system is full. Cannot create file '%s'.\n", name);
}

void delete_file(const char *name) {
    for (int i = 0; i < MAX_FILES; i++) {
        if (file_system[i].is_present && strcmp(file_system[i].name, name) == 0) {
            file_system[i].is_present = 0; // Mark file as deleted
            printf("File '%s' deleted successfully!\n", name);
            return;
        }
    }
    printf("Error: File '%s' not found.\n", name);
}

void list_files() {
    printf("\n--- Current Files in the System ---\n");
    for (int i = 0; i < MAX_FILES; i++) {
        if (file_system[i].is_present) {
            printf("File: %s\n", file_system[i].name);
        }
    }
    printf("-----------------------------------\n");
}

void read_file(const char *name) {
    for (int i = 0; i < MAX_FILES; i++) {
        if (file_system[i].is_present && strcmp(file_system[i].name, name) == 0) {
            printf("Content of file '%s': %s\n", name, file_system[i].content);
            return;
        }
    }
    printf("Error: File '%s' not found.\n", name);
}

void show_menu() {
    printf("\n--- Simple File System Menu ---\n");
    printf("1. Create File\n");
    printf("2. Delete File\n");
    printf("3. List Files\n");
    printf("4. Read File\n");
    printf("5. Exit\n");
    printf("-------------------------------\n");
    printf("Choose an option: ");
}

int main() {
    char filename[MAX_FILENAME_LENGTH];
    char content[MAX_FILE_CONTENT];
    int choice;

    initialize_file_system();

    while (1) {
        show_menu();
        scanf("%d", &choice);
        getchar(); // consume the newline character

        switch (choice) {
            case 1:
                printf("Enter file name: ");
                fgets(filename, MAX_FILENAME_LENGTH, stdin);
                strtok(filename, "\n"); // Remove newline character
                printf("Enter file content: ");
                fgets(content, MAX_FILE_CONTENT, stdin);
                strtok(content, "\n"); // Remove newline character
                create_file(filename, content);
                break;
            case 2:
                printf("Enter file name to delete: ");
                fgets(filename, MAX_FILENAME_LENGTH, stdin);
                strtok(filename, "\n"); // Remove newline character
                delete_file(filename);
                break;
            case 3:
                list_files();
                break;
            case 4:
                printf("Enter file name to read: ");
                fgets(filename, MAX_FILENAME_LENGTH, stdin);
                strtok(filename, "\n"); // Remove newline character
                read_file(filename);
                break;
            case 5:
                printf("Exiting the file system simulation. Goodbye!\n");
                exit(0);
            default:
                printf("Error: Invalid choice. Please try again.\n");
        }
    }

    return 0;
}