//GPT-4o-mini DATASET v1.0 Category: File system simulation ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define MAX_FILENAME 50
#define MAX_CONTENT 256

typedef struct {
    char name[MAX_FILENAME];
    char content[MAX_CONTENT];
    int is_active;
} File;

File file_system[MAX_FILES];

void initialize_file_system() {
    for (int i = 0; i < MAX_FILES; i++) {
        file_system[i].is_active = 0;
    }
}

int create_file(const char *name) {
    for (int i = 0; i < MAX_FILES; i++) {
        if (!file_system[i].is_active) {
            strncpy(file_system[i].name, name, MAX_FILENAME);
            file_system[i].name[MAX_FILENAME - 1] = '\0';
            file_system[i].is_active = 1;
            file_system[i].content[0] = '\0'; // Initialize with empty content
            return 1;
        }
    }
    return 0; // File system full
}

int write_file(const char *name, const char *content) {
    for (int i = 0; i < MAX_FILES; i++) {
        if (file_system[i].is_active && strcmp(file_system[i].name, name) == 0) {
            strncpy(file_system[i].content, content, MAX_CONTENT);
            file_system[i].content[MAX_CONTENT - 1] = '\0'; // Ensure null termination
            return 1;
        }
    }
    return 0; // File not found
}

int read_file(const char *name) {
    for (int i = 0; i < MAX_FILES; i++) {
        if (file_system[i].is_active && strcmp(file_system[i].name, name) == 0) {
            printf("Content of '%s': %s\n", file_system[i].name, file_system[i].content);
            return 1;
        }
    }
    printf("File not found.\n");
    return 0; // File not found
}

int delete_file(const char *name) {
    for (int i = 0; i < MAX_FILES; i++) {
        if (file_system[i].is_active && strcmp(file_system[i].name, name) == 0) {
            file_system[i].is_active = 0; // Mark as inactive
            return 1;
        }
    }
    return 0; // File not found
}

void list_files() {
    printf("Files in the system:\n");
    for (int i = 0; i < MAX_FILES; i++) {
        if (file_system[i].is_active) {
            printf("- %s\n", file_system[i].name);
        }
    }
}

int main() {
    int choice;
    char filename[MAX_FILENAME];
    char content[MAX_CONTENT];

    initialize_file_system();

    while (1) {
        printf("\nFile System Simulation Menu:\n");
        printf("1. Create File\n");
        printf("2. Write to File\n");
        printf("3. Read File\n");
        printf("4. Delete File\n");
        printf("5. List Files\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar(); // To consume newline character after choice

        switch (choice) {
            case 1:
                printf("Enter file name: ");
                fgets(filename, MAX_FILENAME, stdin);
                filename[strcspn(filename, "\n")] = 0; // Remove newline
                if (create_file(filename)) {
                    printf("File '%s' created successfully.\n", filename);
                } else {
                    printf("Failed to create file. File system might be full.\n");
                }
                break;

            case 2:
                printf("Enter file name to write to: ");
                fgets(filename, MAX_FILENAME, stdin);
                filename[strcspn(filename, "\n")] = 0; // Remove newline
                printf("Enter content to write: ");
                fgets(content, MAX_CONTENT, stdin);
                content[strcspn(content, "\n")] = 0; // Remove newline
                if (write_file(filename, content)) {
                    printf("Content written to '%s'.\n", filename);
                } else {
                    printf("File not found.\n");
                }
                break;

            case 3:
                printf("Enter file name to read: ");
                fgets(filename, MAX_FILENAME, stdin);
                filename[strcspn(filename, "\n")] = 0; // Remove newline
                read_file(filename);
                break;

            case 4:
                printf("Enter file name to delete: ");
                fgets(filename, MAX_FILENAME, stdin);
                filename[strcspn(filename, "\n")] = 0; // Remove newline
                if (delete_file(filename)) {
                    printf("File '%s' deleted successfully.\n", filename);
                } else {
                    printf("File not found.\n");
                }
                break;

            case 5:
                list_files();
                break;

            case 6:
                printf("Exiting program.\n");
                exit(0);

            default:
                printf("Invalid choice. Please try again.\n");
        }
    }

    return 0;
}