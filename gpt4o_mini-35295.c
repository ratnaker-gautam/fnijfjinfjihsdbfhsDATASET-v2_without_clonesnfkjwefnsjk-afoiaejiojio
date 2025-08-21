//GPT-4o-mini DATASET v1.0 Category: File system simulation ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define FILENAME_LENGTH 50
#define FILE_CONTENT_LENGTH 256

typedef struct {
    char name[FILENAME_LENGTH];
    char content[FILE_CONTENT_LENGTH];
    int is_used;
} File;

typedef struct {
    File files[MAX_FILES];
    int file_count;
} FileSystem;

void init_file_system(FileSystem *fs) {
    fs->file_count = 0;
    for (int i = 0; i < MAX_FILES; i++) {
        fs->files[i].is_used = 0;
    }
}

void create_file(FileSystem *fs, const char *name) {
    if (fs->file_count >= MAX_FILES) {
        printf("File system is full!\n");
        return;
    }
    for (int i = 0; i < MAX_FILES; i++) {
        if (fs->files[i].is_used == 0) {
            strncpy(fs->files[i].name, name, FILENAME_LENGTH);
            fs->files[i].content[0] = '\0'; // Initialize content as empty
            fs->files[i].is_used = 1;
            fs->file_count++;
            printf("File '%s' created successfully.\n", name);
            return;
        }
    }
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
    printf("File '%s' not found.\n", name);
}

void write_file(FileSystem *fs, const char *name, const char *content) {
    for (int i = 0; i < MAX_FILES; i++) {
        if (fs->files[i].is_used && strcmp(fs->files[i].name, name) == 0) {
            strncpy(fs->files[i].content, content, FILE_CONTENT_LENGTH);
            printf("Content written to file '%s'.\n", name);
            return;
        }
    }
    printf("File '%s' not found.\n", name);
}

void read_file(FileSystem *fs, const char *name) {
    for (int i = 0; i < MAX_FILES; i++) {
        if (fs->files[i].is_used && strcmp(fs->files[i].name, name) == 0) {
            printf("Contents of file '%s': %s\n", name, fs->files[i].content);
            return;
        }
    }
    printf("File '%s' not found.\n", name);
}

void list_files(FileSystem *fs) {
    printf("Files in the system:\n");
    for (int i = 0; i < MAX_FILES; i++) {
        if (fs->files[i].is_used) {
            printf("- %s\n", fs->files[i].name);
        }
    }
}

int main() {
    FileSystem fs;
    init_file_system(&fs);
    int choice;
    char name[FILENAME_LENGTH];
    char content[FILE_CONTENT_LENGTH];

    while (1) {
        printf("Menu:\n");
        printf("1. Create File\n");
        printf("2. Delete File\n");
        printf("3. Write to File\n");
        printf("4. Read from File\n");
        printf("5. List Files\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar(); // Clear newline character from buffer

        switch (choice) {
            case 1:
                printf("Enter filename: ");
                fgets(name, FILENAME_LENGTH, stdin);
                name[strcspn(name, "\n")] = '\0'; // Remove newline character
                create_file(&fs, name);
                break;
            case 2:
                printf("Enter filename to delete: ");
                fgets(name, FILENAME_LENGTH, stdin);
                name[strcspn(name, "\n")] = '\0'; // Remove newline character
                delete_file(&fs, name);
                break;
            case 3:
                printf("Enter filename to write to: ");
                fgets(name, FILENAME_LENGTH, stdin);
                name[strcspn(name, "\n")] = '\0'; // Remove newline character
                printf("Enter content: ");
                fgets(content, FILE_CONTENT_LENGTH, stdin);
                content[strcspn(content, "\n")] = '\0'; // Remove newline character
                write_file(&fs, name, content);
                break;
            case 4:
                printf("Enter filename to read from: ");
                fgets(name, FILENAME_LENGTH, stdin);
                name[strcspn(name, "\n")] = '\0'; // Remove newline character
                read_file(&fs, name);
                break;
            case 5:
                list_files(&fs);
                break;
            case 6:
                exit(0);
            default:
                printf("Invalid choice, please try again.\n");
        }
    }

    return 0;
}