//GPT-4o-mini DATASET v1.0 Category: File system simulation ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 10
#define MAX_FILENAME_LENGTH 50
#define MAX_CONTENT_LENGTH 256

typedef struct {
    char name[MAX_FILENAME_LENGTH];
    char content[MAX_CONTENT_LENGTH];
    int is_used;
} File;

typedef struct {
    File files[MAX_FILES];
    int file_count;
} FileSystem;

void initialize(FileSystem *fs) {
    fs->file_count = 0;
    for (int i = 0; i < MAX_FILES; i++) {
        fs->files[i].is_used = 0;
    }
}

void create_file(FileSystem *fs, const char *name, const char *content) {
    if (fs->file_count >= MAX_FILES) {
        printf("Error: Cannot create more files. Maximum limit reached.\n");
        return;
    }

    for (int i = 0; i < MAX_FILES; i++) {
        if (!fs->files[i].is_used) {
            strncpy(fs->files[i].name, name, MAX_FILENAME_LENGTH);
            strncpy(fs->files[i].content, content, MAX_CONTENT_LENGTH);
            fs->files[i].is_used = 1;
            fs->file_count++;
            printf("File '%s' created successfully.\n", name);
            return;
        }
    }
}

void read_file(FileSystem *fs, const char *name) {
    for (int i = 0; i < MAX_FILES; i++) {
        if (fs->files[i].is_used && strcmp(fs->files[i].name, name) == 0) {
            printf("Reading file '%s':\n%s\n", name, fs->files[i].content);
            return;
        }
    }
    printf("Error: File '%s' not found.\n", name);
}

void delete_file(FileSystem *fs, const char *name) {
    for (int i = 0; i < MAX_FILES; i++) {
        if (fs->files[i].is_used && strcmp(fs->files[i].name, name) == 0) {
            fs->files[i].is_used = 0;
            fs->file_count--;
            printf("File '%s' deleted successfully.\n", name);
            return;
        }
    }
    printf("Error: File '%s' not found.\n", name);
}

void list_files(FileSystem *fs) {
    printf("Listing files in the file system:\n");
    for (int i = 0; i < MAX_FILES; i++) {
        if (fs->files[i].is_used) {
            printf(" - %s\n", fs->files[i].name);
        }
    }
}

void display_menu() {
    printf("\nFile System Menu:\n");
    printf("1. Create File\n");
    printf("2. Read File\n");
    printf("3. Delete File\n");
    printf("4. List Files\n");
    printf("5. Exit\n");
    printf("Choose an option (1-5): ");
}

int main() {
    FileSystem fs;
    initialize(&fs);

    while (1) {
        display_menu();
        int choice;
        scanf("%d", &choice);
        getchar(); // Consume newline

        switch (choice) {
            case 1: {
                char name[MAX_FILENAME_LENGTH];
                char content[MAX_CONTENT_LENGTH];
                printf("Enter file name: ");
                fgets(name, MAX_FILENAME_LENGTH, stdin);
                name[strcspn(name, "\n")] = 0; // Remove newline
                
                printf("Enter file content: ");
                fgets(content, MAX_CONTENT_LENGTH, stdin);
                content[strcspn(content, "\n")] = 0; // Remove newline

                create_file(&fs, name, content);
                break;
            }
            case 2: {
                char name[MAX_FILENAME_LENGTH];
                printf("Enter file name to read: ");
                fgets(name, MAX_FILENAME_LENGTH, stdin);
                name[strcspn(name, "\n")] = 0; // Remove newline
                read_file(&fs, name);
                break;
            }
            case 3: {
                char name[MAX_FILENAME_LENGTH];
                printf("Enter file name to delete: ");
                fgets(name, MAX_FILENAME_LENGTH, stdin);
                name[strcspn(name, "\n")] = 0; // Remove newline
                delete_file(&fs, name);
                break;
            }
            case 4:
                list_files(&fs);
                break;
            case 5:
                printf("Exiting the file system simulator.\n");
                exit(0);
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }
    
    return 0;
}