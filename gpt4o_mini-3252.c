//GPT-4o-mini DATASET v1.0 Category: File system simulation ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 10
#define MAX_FILENAME_LENGTH 20
#define MAX_FILE_SIZE 1024

typedef struct {
    char name[MAX_FILENAME_LENGTH];
    char content[MAX_FILE_SIZE];
    int size;
    int is_used;
} File;

typedef struct {
    File files[MAX_FILES];
} FileSystem;

void init_file_system(FileSystem *fs) {
    for (int i = 0; i < MAX_FILES; i++) {
        fs->files[i].is_used = 0;
        fs->files[i].size = 0;
        strcpy(fs->files[i].name, "");
    }
}

int create_file(FileSystem *fs, const char *name) {
    for (int i = 0; i < MAX_FILES; i++) {
        if (fs->files[i].is_used == 0) {
            fs->files[i].is_used = 1;
            strncpy(fs->files[i].name, name, MAX_FILENAME_LENGTH);
            fs->files[i].size = 0;
            return 1; // Success
        }
    }
    return 0; // Failure: No space
}

int write_file(FileSystem *fs, const char *name, const char *content) {
    for (int i = 0; i < MAX_FILES; i++) {
        if (fs->files[i].is_used && strcmp(fs->files[i].name, name) == 0) {
            int content_length = strlen(content);
            if (content_length + fs->files[i].size < MAX_FILE_SIZE) {
                strncat(fs->files[i].content, content, MAX_FILE_SIZE - fs->files[i].size);
                fs->files[i].size += content_length;
                return 1; // Success
            } else {
                return 0; // Failure: Not enough space
            }
        }
    }
    return -1; // Failure: File not found
}

void read_file(FileSystem *fs, const char *name) {
    for (int i = 0; i < MAX_FILES; i++) {
        if (fs->files[i].is_used && strcmp(fs->files[i].name, name) == 0) {
            printf("Content of file '%s':\n%s\n", fs->files[i].name, fs->files[i].content);
            return;
        }
    }
    printf("File '%s' not found.\n", name);
}

int delete_file(FileSystem *fs, const char *name) {
    for (int i = 0; i < MAX_FILES; i++) {
        if (fs->files[i].is_used && strcmp(fs->files[i].name, name) == 0) {
            fs->files[i].is_used = 0;
            fs->files[i].size = 0;
            strcpy(fs->files[i].name, "");
            strcpy(fs->files[i].content, "");
            return 1; // Success
        }
    }
    return 0; // Failure: File not found
}

void list_files(FileSystem *fs) {
    printf("List of files in the system:\n");
    for (int i = 0; i < MAX_FILES; i++) {
        if (fs->files[i].is_used) {
            printf("- %s (Size: %d bytes)\n", fs->files[i].name, fs->files[i].size);
        }
    }
}

int main() {
    FileSystem fs;
    init_file_system(&fs);

    int choice;
    char filename[MAX_FILENAME_LENGTH];
    char content[MAX_FILE_SIZE];

    while (1) {
        printf("\nFile System Simulation Menu:\n");
        printf("1. Create File\n");
        printf("2. Write to File\n");
        printf("3. Read File\n");
        printf("4. Delete File\n");
        printf("5. List Files\n");
        printf("6. Exit\n");
        printf("Choose an option: ");
        scanf("%d", &choice);
        getchar(); // To consume the newline character

        switch (choice) {
            case 1: // Create File
                printf("Enter filename: ");
                fgets(filename, MAX_FILENAME_LENGTH, stdin);
                filename[strcspn(filename, "\n")] = 0; // Remove newline
                if (create_file(&fs, filename)) {
                    printf("File '%s' created successfully.\n", filename);
                } else {
                    printf("Failed to create file. No space left.\n");
                }
                break;

            case 2: // Write to File
                printf("Enter filename: ");
                fgets(filename, MAX_FILENAME_LENGTH, stdin);
                filename[strcspn(filename, "\n")] = 0; // Remove newline
                printf("Enter content: ");
                fgets(content, MAX_FILE_SIZE, stdin);
                content[strcspn(content, "\n")] = 0; // Remove newline
                if (write_file(&fs, filename, content) == 1) {
                    printf("Content written to '%s'.\n", filename);
                } else {
                    printf("Failed to write to file. Check if it exists and has enough space.\n");
                }
                break;

            case 3: // Read File
                printf("Enter filename: ");
                fgets(filename, MAX_FILENAME_LENGTH, stdin);
                filename[strcspn(filename, "\n")] = 0; // Remove newline
                read_file(&fs, filename);
                break;

            case 4: // Delete File
                printf("Enter filename: ");
                fgets(filename, MAX_FILENAME_LENGTH, stdin);
                filename[strcspn(filename, "\n")] = 0; // Remove newline
                if (delete_file(&fs, filename)) {
                    printf("File '%s' deleted successfully.\n", filename);
                } else {
                    printf("Failed to delete file. It may not exist.\n");
                }
                break;

            case 5: // List Files
                list_files(&fs);
                break;

            case 6: // Exit
                printf("Exiting the program.\n");
                exit(0);

            default:
                printf("Invalid option! Please try again.\n");
        }
    }
    return 0;
}