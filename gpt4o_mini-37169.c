//GPT-4o-mini DATASET v1.0 Category: File system simulation ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define FILENAME_LENGTH 50
#define FILE_CONTENT_LENGTH 256

typedef struct {
    char name[FILENAME_LENGTH];
    char content[FILE_CONTENT_LENGTH];
    int is_deleted;
} File;

typedef struct {
    File files[MAX_FILES];
    int file_count;
} FileSystem;

void initialize(FileSystem *fs) {
    fs->file_count = 0;
    for (int i = 0; i < MAX_FILES; i++) {
        fs->files[i].is_deleted = 0;
    }
}

void create_file(FileSystem *fs, const char *name, const char *content) {
    if (fs->file_count >= MAX_FILES) {
        printf("File limit reached. Unable to create new file.\n");
        return;
    }
    
    for (int i = 0; i < fs->file_count; i++) {
        if (strcmp(fs->files[i].name, name) == 0 && !fs->files[i].is_deleted) {
            printf("File with name '%s' already exists.\n", name);
            return;
        }
    }
    
    File new_file;
    strcpy(new_file.name, name);
    strcpy(new_file.content, content);
    new_file.is_deleted = 0;

    fs->files[fs->file_count] = new_file;
    fs->file_count++;
    
    printf("File '%s' created successfully!\n", name);
}

void read_file(const FileSystem *fs, const char *name) {
    for (int i = 0; i < fs->file_count; i++) {
        if (strcmp(fs->files[i].name, name) == 0 && !fs->files[i].is_deleted) {
            printf("Reading file '%s':\n", name);
            printf("%s\n", fs->files[i].content);
            return;
        }
    }
    printf("File '%s' not found or has been deleted.\n", name);
}

void delete_file(FileSystem *fs, const char *name) {
    for (int i = 0; i < fs->file_count; i++) {
        if (strcmp(fs->files[i].name, name) == 0 && !fs->files[i].is_deleted) {
            fs->files[i].is_deleted = 1;
            printf("File '%s' deleted successfully!\n", name);
            return;
        }
    }
    printf("File '%s' not found or has already been deleted.\n", name);
}

void list_files(const FileSystem *fs) {
    printf("Files in the system:\n");
    for (int i = 0; i < fs->file_count; i++) {
        if (!fs->files[i].is_deleted) {
            printf("- %s\n", fs->files[i].name);
        }
    }
}

int main() {
    FileSystem fs;
    initialize(&fs);
    
    int choice;
    char name[FILENAME_LENGTH];
    char content[FILE_CONTENT_LENGTH];

    do {
        printf("\n--- Simple File System Simulation ---\n");
        printf("1. Create file\n");
        printf("2. Read file\n");
        printf("3. Delete file\n");
        printf("4. List files\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar(); // Consume newline
        
        switch (choice) {
            case 1:
                printf("Enter file name: ");
                fgets(name, FILENAME_LENGTH, stdin);
                name[strcspn(name, "\n")] = '\0'; // Remove newline
                
                printf("Enter file content: ");
                fgets(content, FILE_CONTENT_LENGTH, stdin);
                content[strcspn(content, "\n")] = '\0'; // Remove newline
                
                create_file(&fs, name, content);
                break;
            case 2:
                printf("Enter file name to read: ");
                fgets(name, FILENAME_LENGTH, stdin);
                name[strcspn(name, "\n")] = '\0'; // Remove newline
                read_file(&fs, name);
                break;
            case 3:
                printf("Enter file name to delete: ");
                fgets(name, FILENAME_LENGTH, stdin);
                name[strcspn(name, "\n")] = '\0'; // Remove newline
                delete_file(&fs, name);
                break;
            case 4:
                list_files(&fs);
                break;
            case 5:
                printf("Exiting the file system simulation. Goodbye!\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 5);
    
    return 0;
}