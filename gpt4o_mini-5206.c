//GPT-4o-mini DATASET v1.0 Category: File system simulation ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define MAX_FILENAME_LENGTH 100
#define MAX_CONTENT_LENGTH 1000

typedef struct {
    char name[MAX_FILENAME_LENGTH];
    char content[MAX_CONTENT_LENGTH];
    int is_empty;
} File;

typedef struct {
    File files[MAX_FILES];
    int file_count;
} FileSystem;

// Function declarations
void initialize_file_system(FileSystem *fs);
void create_file(FileSystem *fs, const char *filename, const char *content);
void read_file(const FileSystem *fs, const char *filename);
void list_files(const FileSystem *fs);
void delete_file(FileSystem *fs, const char *filename);
void display_menu();

int main() {
    FileSystem fs;
    int choice;
    char filename[MAX_FILENAME_LENGTH];
    char content[MAX_CONTENT_LENGTH];

    initialize_file_system(&fs);

    while (1) {
        display_menu();
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar(); // to consume the newline character left by scanf

        switch (choice) {
            case 1:
                printf("Enter filename: ");
                fgets(filename, sizeof(filename), stdin);
                strtok(filename, "\n"); // Remove newline character
                printf("Enter content: ");
                fgets(content, sizeof(content), stdin);
                strtok(content, "\n"); // Remove newline character
                create_file(&fs, filename, content);
                break;

            case 2:
                printf("Enter filename to read: ");
                fgets(filename, sizeof(filename), stdin);
                strtok(filename, "\n");
                read_file(&fs, filename);
                break;

            case 3:
                list_files(&fs);
                break;

            case 4:
                printf("Enter filename to delete: ");
                fgets(filename, sizeof(filename), stdin);
                strtok(filename, "\n");
                delete_file(&fs, filename);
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

// Function implementations
void initialize_file_system(FileSystem *fs) {
    fs->file_count = 0;
    for (int i = 0; i < MAX_FILES; i++) {
        fs->files[i].is_empty = 1; // Mark files as empty
    }
}

void create_file(FileSystem *fs, const char *filename, const char *content) {
    if (fs->file_count >= MAX_FILES) {
        printf("File system is full. Cannot create new file.\n");
        return;
    }
    for (int i = 0; i < fs->file_count; i++) {
        if (strcmp(fs->files[i].name, filename) == 0) {
            printf("File with this name already exists. Choose a different name.\n");
            return;
        }
    }
    strcpy(fs->files[fs->file_count].name, filename);
    strcpy(fs->files[fs->file_count].content, content);
    fs->files[fs->file_count].is_empty = 0;
    fs->file_count++;
    printf("File '%s' created successfully.\n", filename);
}

void read_file(const FileSystem *fs, const char *filename) {
    for (int i = 0; i < fs->file_count; i++) {
        if (strcmp(fs->files[i].name, filename) == 0) {
            printf("Content of file '%s':\n%s\n", filename, fs->files[i].content);
            return;
        }
    }
    printf("File '%s' not found.\n", filename);
}

void list_files(const FileSystem *fs) {
    if (fs->file_count == 0) {
        printf("No files in the file system.\n");
        return;
    }
    printf("List of files:\n");
    for (int i = 0; i < fs->file_count; i++) {
        printf("- %s\n", fs->files[i].name);
    }
}

void delete_file(FileSystem *fs, const char *filename) {
    for (int i = 0; i < fs->file_count; i++) {
        if (strcmp(fs->files[i].name, filename) == 0) {
            for (int j = i; j < fs->file_count - 1; j++) {
                fs->files[j] = fs->files[j + 1];
            }
            fs->file_count--;
            printf("File '%s' deleted successfully.\n", filename);
            return;
        }
    }
    printf("File '%s' not found.\n", filename);
}

void display_menu() {
    printf("\n===== File System Simulation Menu =====\n");
    printf("1. Create File\n");
    printf("2. Read File\n");
    printf("3. List Files\n");
    printf("4. Delete File\n");
    printf("5. Exit\n");
    printf("=======================================\n");
}