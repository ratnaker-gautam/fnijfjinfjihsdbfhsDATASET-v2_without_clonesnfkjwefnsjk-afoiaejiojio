//GPT-4o-mini DATASET v1.0 Category: File system simulation ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define FILENAME_LENGTH 50
#define CONTENT_LENGTH 256

typedef struct {
    char name[FILENAME_LENGTH];
    char content[CONTENT_LENGTH];
    int in_use;
} File;

File file_system[MAX_FILES];

void initialize_file_system() {
    for (int i = 0; i < MAX_FILES; i++) {
        file_system[i].in_use = 0;
    }
}

void create_file() {
    char name[FILENAME_LENGTH];
    char content[CONTENT_LENGTH];
    
    printf("Enter file name: ");
    scanf("%s", name);
    
    for (int i = 0; i < MAX_FILES; i++) {
        if (file_system[i].in_use && strcmp(file_system[i].name, name) == 0) {
            printf("File with name '%s' already exists\n", name);
            return;
        }
    }

    for (int i = 0; i < MAX_FILES; i++) {
        if (!file_system[i].in_use) {
            strcpy(file_system[i].name, name);
            printf("Enter file content: ");
            getchar(); // Clear the newline character from buffer
            fgets(content, CONTENT_LENGTH, stdin);
            strcpy(file_system[i].content, content);
            file_system[i].in_use = 1;
            printf("File '%s' created successfully!\n", name);
            return;
        }
    }

    printf("File system is full, cannot create new file!\n");
}

void delete_file() {
    char name[FILENAME_LENGTH];
    printf("Enter file name to delete: ");
    scanf("%s", name);
    
    for (int i = 0; i < MAX_FILES; i++) {
        if (file_system[i].in_use && strcmp(file_system[i].name, name) == 0) {
            file_system[i].in_use = 0;
            printf("File '%s' deleted successfully!\n", name);
            return;
        }
    }

    printf("File '%s' not found!\n", name);
}

void list_files() {
    printf("List of files:\n");
    for (int i = 0; i < MAX_FILES; i++) {
        if (file_system[i].in_use) {
            printf("- %s\n", file_system[i].name);
        }
    }
}

void read_file() {
    char name[FILENAME_LENGTH];
    printf("Enter file name to read: ");
    scanf("%s", name);
    
    for (int i = 0; i < MAX_FILES; i++) {
        if (file_system[i].in_use && strcmp(file_system[i].name, name) == 0) {
            printf("Content of '%s':\n%s\n", name, file_system[i].content);
            return;
        }
    }

    printf("File '%s' not found!\n", name);
}

int main() {
    initialize_file_system();

    int choice;

    do {
        printf("\nFile System Simulation Menu:\n");
        printf("1. Create File\n");
        printf("2. Delete File\n");
        printf("3. List Files\n");
        printf("4. Read File\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                create_file();
                break;
            case 2:
                delete_file();
                break;
            case 3:
                list_files();
                break;
            case 4:
                read_file();
                break;
            case 5:
                printf("Exiting the file system simulation. Goodbye!\n");
                break;
            default:
                printf("Invalid choice, please try again.\n");
                break;
        }
    } while (choice != 5);
    
    return 0;
}