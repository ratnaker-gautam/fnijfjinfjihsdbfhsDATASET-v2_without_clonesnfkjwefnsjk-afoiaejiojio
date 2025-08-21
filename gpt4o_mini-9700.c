//GPT-4o-mini DATASET v1.0 Category: File system simulation ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define MAX_NAME_LENGTH 50
#define CONTENT_LENGTH 256

typedef struct {
    char name[MAX_NAME_LENGTH];
    char content[CONTENT_LENGTH];
    int is_used;
} File;

typedef struct {
    char name[MAX_NAME_LENGTH];
    File files[MAX_FILES];
    int file_count;
} Directory;

Directory root;

void initialize_file_system() {
    strcpy(root.name, "root");
    root.file_count = 0;
}

void create_file() {
    if (root.file_count >= MAX_FILES) {
        printf("Error: Maximum file limit reached.\n");
        return;
    }
    File new_file;
    printf("Enter the file name: ");
    scanf("%s", new_file.name);
    
    printf("Enter file content: ");
    getchar(); // Clear the newline character
    fgets(new_file.content, CONTENT_LENGTH, stdin);
    new_file.content[strcspn(new_file.content, "\n")] = 0; // Remove newline from input
    new_file.is_used = 1;

    root.files[root.file_count] = new_file;
    root.file_count++;

    printf("File '%s' created successfully!\n", new_file.name);
}

void read_file() {
    char filename[MAX_NAME_LENGTH];
    printf("Enter the file name to read: ");
    scanf("%s", filename);

    for (int i = 0; i < root.file_count; i++) {
        if (strcmp(root.files[i].name, filename) == 0 && root.files[i].is_used) {
            printf("Content of '%s': %s\n", filename, root.files[i].content);
            return;
        }
    }

    printf("Error: File '%s' not found.\n", filename);
}

void write_file() {
    char filename[MAX_NAME_LENGTH];
    printf("Enter the file name to write: ");
    scanf("%s", filename);

    for (int i = 0; i < root.file_count; i++) {
        if (strcmp(root.files[i].name, filename) == 0 && root.files[i].is_used) {
            printf("Enter new content for '%s': ", filename);
            getchar(); // Clear the newline character
            fgets(root.files[i].content, CONTENT_LENGTH, stdin);
            root.files[i].content[strcspn(root.files[i].content, "\n")] = 0; // Remove newline
            printf("File '%s' updated successfully!\n", filename);
            return;
        }
    }

    printf("Error: File '%s' not found.\n", filename);
}

void delete_file() {
    char filename[MAX_NAME_LENGTH];
    printf("Enter the file name to delete: ");
    scanf("%s", filename);

    for (int i = 0; i < root.file_count; i++) {
        if (strcmp(root.files[i].name, filename) == 0 && root.files[i].is_used) {
            root.files[i].is_used = 0; // Mark file as deleted
            printf("File '%s' deleted successfully!\n", filename);
            return;
        }
    }

    printf("Error: File '%s' not found.\n", filename);
}

void display_menu() {
    printf("\n--- Simple File System Menu ---\n");
    printf("1. Create File\n");
    printf("2. Read File\n");
    printf("3. Write File\n");
    printf("4. Delete File\n");
    printf("5. Exit\n");
    printf("Select an option: ");
}

int main() {
    initialize_file_system();

    int option;
    while (1) {
        display_menu();
        scanf("%d", &option);

        switch (option) {
            case 1:
                create_file();
                break;
            case 2:
                read_file();
                break;
            case 3:
                write_file();
                break;
            case 4:
                delete_file();
                break;
            case 5:
                printf("Exiting the file system. Bye!\n");
                exit(0);
            default:
                printf("Invalid option. Please try again.\n");
        }
    }

    return 0;
}