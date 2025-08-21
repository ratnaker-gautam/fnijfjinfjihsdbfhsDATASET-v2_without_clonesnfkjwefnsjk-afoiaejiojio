//GPT-4o-mini DATASET v1.0 Category: File system simulation ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 10
#define MAX_FILENAME 20
#define MAX_FILESIZE 100

typedef struct {
    char name[MAX_FILENAME];
    char content[MAX_FILESIZE];
    int size;
    int is_active;
} File;

File file_system[MAX_FILES];

void initialize_file_system() {
    for (int i = 0; i < MAX_FILES; i++) {
        file_system[i].is_active = 0;
        file_system[i].size = 0;
    }
}

void create_file() {
    char filename[MAX_FILENAME];
    printf("Enter the name of the file (max %d characters): ", MAX_FILENAME - 1);
    scanf("%s", filename);

    for (int i = 0; i < MAX_FILES; i++) {
        if (!file_system[i].is_active) {
            strncpy(file_system[i].name, filename, MAX_FILENAME);
            file_system[i].is_active = 1;
            file_system[i].size = 0;
            printf("File '%s' created successfully.\n", filename);
            return;
        }
    }
    printf("Error: File system is full. Cannot create more files.\n");
}

void write_file() {
    char filename[MAX_FILENAME];
    char content[MAX_FILESIZE];
    printf("Enter the name of the file to write to: ");
    scanf("%s", filename);

    for (int i = 0; i < MAX_FILES; i++) {
        if (file_system[i].is_active && strcmp(file_system[i].name, filename) == 0) {
            printf("Enter content to write (max %d characters): ", MAX_FILESIZE - 1);
            scanf(" %[^\n]", content);
            strncpy(file_system[i].content, content, MAX_FILESIZE);
            file_system[i].size = strlen(content);
            printf("Content written to file '%s'.\n", filename);
            return;
        }
    }
    printf("Error: File '%s' not found.\n", filename);
}

void read_file() {
    char filename[MAX_FILENAME];
    printf("Enter the name of the file to read from: ");
    scanf("%s", filename);

    for (int i = 0; i < MAX_FILES; i++) {
        if (file_system[i].is_active && strcmp(file_system[i].name, filename) == 0) {
            if (file_system[i].size > 0) {
                printf("Content of file '%s': %s\n", filename, file_system[i].content);
            } else {
                printf("File '%s' is empty.\n", filename);
            }
            return;
        }
    }
    printf("Error: File '%s' not found.\n", filename);
}

void delete_file() {
    char filename[MAX_FILENAME];
    printf("Enter the name of the file to delete: ");
    scanf("%s", filename);

    for (int i = 0; i < MAX_FILES; i++) {
        if (file_system[i].is_active && strcmp(file_system[i].name, filename) == 0) {
            file_system[i].is_active = 0;
            printf("File '%s' deleted successfully.\n", filename);
            return;
        }
    }
    printf("Error: File '%s' not found.\n", filename);
}

void display_menu() {
    printf("\n--- Simple File System Simulation ---\n");
    printf("1. Create File\n");
    printf("2. Write to File\n");
    printf("3. Read from File\n");
    printf("4. Delete File\n");
    printf("5. Exit\n");
}

int main() {
    int choice;
    initialize_file_system();

    while (1) {
        display_menu();
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                create_file();
                break;
            case 2:
                write_file();
                break;
            case 3:
                read_file();
                break;
            case 4:
                delete_file();
                break;
            case 5:
                printf("Exiting the program. Goodbye!\n");
                exit(0);
            default:
                printf("Invalid choice. Please try again.\n");
                break;
        }
    }

    return 0;
}