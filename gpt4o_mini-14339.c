//GPT-4o-mini DATASET v1.0 Category: File system simulation ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 10
#define FILENAME_LENGTH 50
#define FILE_CONTENT_LENGTH 256

typedef struct {
    char name[FILENAME_LENGTH];
    char content[FILE_CONTENT_LENGTH];
    int is_used;
} File;

File file_system[MAX_FILES];

// Function prototypes
void initialize_file_system();
int create_file(const char *name, const char *content);
void read_file(const char *name);
void write_file(const char *name, const char *content);
void delete_file(const char *name);
void list_files();
void display_menu();

int main() {
    initialize_file_system();
    int choice;
    char name[FILENAME_LENGTH];
    char content[FILE_CONTENT_LENGTH];

    do {
        display_menu();
        printf("Choose an option (0-6): ");
        scanf("%d", &choice);
        getchar(); // to consume the newline character

        switch (choice) {
            case 1:
                printf("Enter file name: ");
                fgets(name, sizeof(name), stdin);
                name[strcspn(name, "\n")] = 0; // Remove newline character
                printf("Enter file content: ");
                fgets(content, sizeof(content), stdin);
                content[strcspn(content, "\n")] = 0; // Remove newline character
                create_file(name, content);
                break;

            case 2:
                printf("Enter file name to read: ");
                fgets(name, sizeof(name), stdin);
                name[strcspn(name, "\n")] = 0; // Remove newline character
                read_file(name);
                break;

            case 3:
                printf("Enter file name to write: ");
                fgets(name, sizeof(name), stdin);
                name[strcspn(name, "\n")] = 0; // Remove newline character
                printf("Enter new content: ");
                fgets(content, sizeof(content), stdin);
                content[strcspn(content, "\n")] = 0; // Remove newline character
                write_file(name, content);
                break;

            case 4:
                printf("Enter file name to delete: ");
                fgets(name, sizeof(name), stdin);
                name[strcspn(name, "\n")] = 0; // Remove newline character
                delete_file(name);
                break;

            case 5:
                list_files();
                break;

            case 0:
                printf("Exiting...\n");
                break;

            default:
                printf("Invalid option! Please choose again.\n");
        }
    } while (choice != 0);

    return 0;
}

void initialize_file_system() {
    for (int i = 0; i < MAX_FILES; i++) {
        file_system[i].is_used = 0;
    }
}

int create_file(const char *name, const char *content) {
    for (int i = 0; i < MAX_FILES; i++) {
        if (!file_system[i].is_used) {
            strncpy(file_system[i].name, name, FILENAME_LENGTH);
            strncpy(file_system[i].content, content, FILE_CONTENT_LENGTH);
            file_system[i].is_used = 1;
            printf("File '%s' created successfully.\n", name);
            return 0;
        }
    }
    printf("Error: Maximum file limit reached. Cannot create more files.\n");
    return -1;
}

void read_file(const char *name) {
    for (int i = 0; i < MAX_FILES; i++) {
        if (file_system[i].is_used && strcmp(file_system[i].name, name) == 0) {
            printf("Contents of file '%s': %s\n", name, file_system[i].content);
            return;
        }
    }
    printf("Error: File '%s' not found.\n", name);
}

void write_file(const char *name, const char *content) {
    for (int i = 0; i < MAX_FILES; i++) {
        if (file_system[i].is_used && strcmp(file_system[i].name, name) == 0) {
            strncpy(file_system[i].content, content, FILE_CONTENT_LENGTH);
            printf("File '%s' updated successfully.\n", name);
            return;
        }
    }
    printf("Error: File '%s' not found.\n", name);
}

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

void list_files() {
    printf("Listing all files:\n");
    for (int i = 0; i < MAX_FILES; i++) {
        if (file_system[i].is_used) {
            printf("- %s\n", file_system[i].name);
        }
    }
}
 
void display_menu() {
    printf("\n== File Management System ==\n");
    printf("1. Create a file\n");
    printf("2. Read a file\n");
    printf("3. Write to a file\n");
    printf("4. Delete a file\n");
    printf("5. List all files\n");
    printf("0. Exit\n");
}