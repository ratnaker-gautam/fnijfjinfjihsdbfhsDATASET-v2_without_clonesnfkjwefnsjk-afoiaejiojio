//GPT-4o-mini DATASET v1.0 Category: File system simulation ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define MAX_NAME_LENGTH 50
#define MAX_CONTENT_LENGTH 256

typedef struct {
    char name[MAX_NAME_LENGTH];
    char content[MAX_CONTENT_LENGTH];
    int size;
} File;

typedef struct {
    File files[MAX_FILES];
    int file_count;
} FileSystem;

void initialize(FileSystem *fs) {
    fs->file_count = 0;
}

void create_file(FileSystem *fs, const char *name, const char *content) {
    if (fs->file_count < MAX_FILES) {
        strcpy(fs->files[fs->file_count].name, name);
        strncpy(fs->files[fs->file_count].content, content, MAX_CONTENT_LENGTH);
        fs->files[fs->file_count].size = strlen(content);
        fs->file_count++;
        printf("File '%s' created successfully!\n", name);
    } else {
        printf("Error: File system is full!\n");
    }
}

void read_file(FileSystem *fs, const char *name) {
    for (int i = 0; i < fs->file_count; i++) {
        if (strcmp(fs->files[i].name, name) == 0) {
            printf("Reading file '%s':\n", fs->files[i].name);
            printf("%s\n", fs->files[i].content);
            return;
        }
    }
    printf("Error: File '%s' not found!\n", name);
}

void delete_file(FileSystem *fs, const char *name) {
    for (int i = 0; i < fs->file_count; i++) {
        if (strcmp(fs->files[i].name, name) == 0) {
            // Shift the remaining files down
            for (int j = i; j < fs->file_count - 1; j++) {
                fs->files[j] = fs->files[j + 1];
            }
            fs->file_count--;
            printf("File '%s' deleted successfully!\n", name);
            return;
        }
    }
    printf("Error: File '%s' not found!\n", name);
}

void list_files(FileSystem *fs) {
    if (fs->file_count == 0) {
        printf("No files in the system.\n");
        return;
    }
    printf("Files in the file system:\n");
    for (int i = 0; i < fs->file_count; i++) {
        printf("- %s (Size: %d bytes)\n", fs->files[i].name, fs->files[i].size);
    }
}

void menu() {
    printf("\n--- File System Simulation Menu ---\n");
    printf("1. Create File\n");
    printf("2. Read File\n");
    printf("3. Delete File\n");
    printf("4. List Files\n");
    printf("5. Exit\n");
    printf("----------------------------------------\n");
}

int main() {
    FileSystem fs;
    initialize(&fs);
    
    int choice;
    char name[MAX_NAME_LENGTH];
    char content[MAX_CONTENT_LENGTH];

    while (1) {
        menu();
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar(); // Consume newline character
        
        switch (choice) {
            case 1:
                printf("Enter file name: ");
                fgets(name, MAX_NAME_LENGTH, stdin);
                name[strcspn(name, "\n")] = 0; // Remove newline character
                
                printf("Enter file content: ");
                fgets(content, MAX_CONTENT_LENGTH, stdin);
                content[strcspn(content, "\n")] = 0; // Remove newline character
                
                create_file(&fs, name, content);
                break;
            case 2:
                printf("Enter file name to read: ");
                fgets(name, MAX_NAME_LENGTH, stdin);
                name[strcspn(name, "\n")] = 0; // Remove newline character
                
                read_file(&fs, name);
                break;
            case 3:
                printf("Enter file name to delete: ");
                fgets(name, MAX_NAME_LENGTH, stdin);
                name[strcspn(name, "\n")] = 0; // Remove newline character
                
                delete_file(&fs, name);
                break;
            case 4:
                list_files(&fs);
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