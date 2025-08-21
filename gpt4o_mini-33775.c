//GPT-4o-mini DATASET v1.0 Category: File system simulation ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define MAX_FILENAME_LENGTH 50
#define MAX_CONTENT_LENGTH 256

typedef struct {
    char name[MAX_FILENAME_LENGTH];
    char content[MAX_CONTENT_LENGTH];
    int is_active; // 1 for active, 0 for inactive
} File;

typedef struct {
    File files[MAX_FILES];
    int file_count;
} FileSystem;

// Function prototypes
void create_file(FileSystem *fs, const char *name, const char *content);
void read_file(const FileSystem *fs, const char *name);
void delete_file(FileSystem *fs, const char *name);
void list_files(const FileSystem *fs);
int find_file_index(const FileSystem *fs, const char *name);

// Main function
int main() {
    FileSystem fs;
    fs.file_count = 0;

    int choice;
    char filename[MAX_FILENAME_LENGTH];
    char content[MAX_CONTENT_LENGTH];

    do {
        printf("\n--- Simple File System Simulation ---\n");
        printf("1. Create File\n");
        printf("2. Read File\n");
        printf("3. Delete File\n");
        printf("4. List Files\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar(); // Clear newline character

        switch (choice) {
            case 1:
                printf("Enter filename: ");
                fgets(filename, MAX_FILENAME_LENGTH, stdin);
                filename[strcspn(filename, "\n")] = '\0'; // Remove newline
                printf("Enter content: ");
                fgets(content, MAX_CONTENT_LENGTH, stdin);
                content[strcspn(content, "\n")] = '\0'; // Remove newline
                create_file(&fs, filename, content);
                break;

            case 2:
                printf("Enter filename to read: ");
                fgets(filename, MAX_FILENAME_LENGTH, stdin);
                filename[strcspn(filename, "\n")] = '\0'; // Remove newline
                read_file(&fs, filename);
                break;

            case 3:
                printf("Enter filename to delete: ");
                fgets(filename, MAX_FILENAME_LENGTH, stdin);
                filename[strcspn(filename, "\n")] = '\0'; // Remove newline
                delete_file(&fs, filename);
                break;

            case 4:
                list_files(&fs);
                break;

            case 5:
                printf("Exiting... \n");
                break;

            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 5);

    return 0;
}

// Function definitions
void create_file(FileSystem *fs, const char *name, const char *content) {
    if (fs->file_count >= MAX_FILES) {
        printf("File system is full.\n");
        return;
    }
    
    int index = find_file_index(fs, name);
    if (index != -1) {
        printf("File with name '%s' already exists.\n", name);
        return;
    }
    
    strcpy(fs->files[fs->file_count].name, name);
    strcpy(fs->files[fs->file_count].content, content);
    fs->files[fs->file_count].is_active = 1;
    fs->file_count++;
    printf("File '%s' created successfully.\n", name);
}

void read_file(const FileSystem *fs, const char *name) {
    int index = find_file_index(fs, name);
    if (index == -1 || fs->files[index].is_active == 0) {
        printf("File '%s' not found.\n", name);
        return;
    }
    
    printf("Content of '%s': %s\n", fs->files[index].name, fs->files[index].content);
}

void delete_file(FileSystem *fs, const char *name) {
    int index = find_file_index(fs, name);
    if (index == -1 || fs->files[index].is_active == 0) {
        printf("File '%s' not found.\n", name);
        return;
    }
    
    fs->files[index].is_active = 0;
    printf("File '%s' deleted successfully.\n", name);
}

void list_files(const FileSystem *fs) {
    if (fs->file_count == 0) {
        printf("No files in the system.\n");
        return;
    }
    
    printf("List of files:\n");
    for (int i = 0; i < fs->file_count; i++) {
        if (fs->files[i].is_active) {
            printf("- %s\n", fs->files[i].name);
        }
    }
}

int find_file_index(const FileSystem *fs, const char *name) {
    for (int i = 0; i < fs->file_count; i++) {
        if (fs->files[i].is_active && strcmp(fs->files[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}