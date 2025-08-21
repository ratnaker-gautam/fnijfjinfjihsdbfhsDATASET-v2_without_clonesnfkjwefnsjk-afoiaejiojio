//GPT-4o-mini DATASET v1.0 Category: File system simulation ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 10
#define FILENAME_LENGTH 20
#define FILE_CONTENT_LENGTH 100

typedef struct {
    char name[FILENAME_LENGTH];
    char content[FILE_CONTENT_LENGTH];
    int exists;
} File;

File filesystem[MAX_FILES];

void initialize_filesystem() {
    for (int i = 0; i < MAX_FILES; i++) {
        filesystem[i].exists = 0;
    }
}

void create_file(const char *name, const char *content) {
    for (int i = 0; i < MAX_FILES; i++) {
        if (!filesystem[i].exists) {
            strncpy(filesystem[i].name, name, FILENAME_LENGTH);
            strncpy(filesystem[i].content, content, FILE_CONTENT_LENGTH);
            filesystem[i].exists = 1;
            printf("File '%s' created successfully.\n", name);
            return;
        }
    }
    printf("Error: Filesystem is full. Cannot create more files.\n");
}

void read_file(const char *name) {
    for (int i = 0; i < MAX_FILES; i++) {
        if (filesystem[i].exists && strcmp(filesystem[i].name, name) == 0) {
            printf("Reading file '%s':\n%s\n", name, filesystem[i].content);
            return;
        }
    }
    printf("Error: File '%s' not found.\n", name);
}

void delete_file(const char *name) {
    for (int i = 0; i < MAX_FILES; i++) {
        if (filesystem[i].exists && strcmp(filesystem[i].name, name) == 0) {
            filesystem[i].exists = 0;
            printf("File '%s' deleted successfully.\n", name);
            return;
        }
    }
    printf("Error: File '%s' not found.\n", name);
}

void list_files() {
    printf("Files in the filesystem:\n");
    for (int i = 0; i < MAX_FILES; i++) {
        if (filesystem[i].exists) {
            printf("- %s\n", filesystem[i].name);
        }
    }
}

int main() {
    initialize_filesystem();
    
    int choice;
    char filename[FILENAME_LENGTH];
    char content[FILE_CONTENT_LENGTH];
    
    while (1) {
        printf("\nFile System Simulation Menu:\n");
        printf("1. Create File\n");
        printf("2. Read File\n");
        printf("3. Delete File\n");
        printf("4. List Files\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                printf("Enter filename: ");
                scanf("%s", filename);
                printf("Enter content: ");
                getchar(); // Clear newline from previous input
                fgets(content, FILE_CONTENT_LENGTH, stdin);
                content[strcspn(content, "\n")] = 0; // Remove newline character
                create_file(filename, content);
                break;
            case 2:
                printf("Enter filename: ");
                scanf("%s", filename);
                read_file(filename);
                break;
            case 3:
                printf("Enter filename: ");
                scanf("%s", filename);
                delete_file(filename);
                break;
            case 4:
                list_files();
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