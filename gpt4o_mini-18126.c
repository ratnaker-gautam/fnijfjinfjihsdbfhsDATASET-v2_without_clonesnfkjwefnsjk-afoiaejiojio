//GPT-4o-mini DATASET v1.0 Category: File system simulation ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define MAX_FILENAME_LENGTH 50
#define MAX_FILESIZE 1024

typedef struct File {
    char name[MAX_FILENAME_LENGTH];
    char content[MAX_FILESIZE];
    int size;
} File;

typedef struct FileSystem {
    File files[MAX_FILES];
    int file_count;
} FileSystem;

void init_file_system(FileSystem *fs) {
    fs->file_count = 0;
}

void create_file(FileSystem *fs, const char *name) {
    if (fs->file_count >= MAX_FILES) {
        printf("Error: Maximum file limit reached.\n");
        return;
    }
    for (int i = 0; i < fs->file_count; i++) {
        if (strcmp(fs->files[i].name, name) == 0) {
            printf("Error: File already exists.\n");
            return;
        }
    }
    strncpy(fs->files[fs->file_count].name, name, MAX_FILENAME_LENGTH);
    fs->files[fs->file_count].size = 0;
    fs->files[fs->file_count].content[0] = '\0';
    fs->file_count++;
    printf("File '%s' created successfully.\n", name);
}

void write_to_file(FileSystem *fs, const char *name, const char *content) {
    for (int i = 0; i < fs->file_count; i++) {
        if (strcmp(fs->files[i].name, name) == 0) {
            if (strlen(content) + fs->files[i].size >= MAX_FILESIZE) {
                printf("Error: Not enough space to write content to file '%s'.\n", name);
                return;
            }
            strcat(fs->files[i].content, content);
            fs->files[i].size += strlen(content);
            printf("Content written to file '%s'.\n", name);
            return;
        }
    }
    printf("Error: File '%s' not found.\n", name);
}

void read_file(const FileSystem *fs, const char *name) {
    for (int i = 0; i < fs->file_count; i++) {
        if (strcmp(fs->files[i].name, name) == 0) {
            printf("Contents of file '%s':\n%s\n", name, fs->files[i].content);
            return;
        }
    }
    printf("Error: File '%s' not found.\n", name);
}

void delete_file(FileSystem *fs, const char *name) {
    for (int i = 0; i < fs->file_count; i++) {
        if (strcmp(fs->files[i].name, name) == 0) {
            for (int j = i; j < fs->file_count - 1; j++) {
                fs->files[j] = fs->files[j + 1];
            }
            fs->file_count--;
            printf("File '%s' deleted successfully.\n", name);
            return;
        }
    }
    printf("Error: File '%s' not found.\n", name);
}

void list_files(const FileSystem *fs) {
    if (fs->file_count == 0) {
        printf("No files in the file system.\n");
        return;
    }
    printf("Files in the file system:\n");
    for (int i = 0; i < fs->file_count; i++) {
        printf(" - %s (%d bytes)\n", fs->files[i].name, fs->files[i].size);
    }
}

int main() {
    FileSystem fs;
    init_file_system(&fs);
    
    int choice;
    char filename[MAX_FILENAME_LENGTH];
    char content[MAX_FILESIZE];

    while (1) {
        printf("\nSimple File System Simulation\n");
        printf("1. Create File\n");
        printf("2. Write to File\n");
        printf("3. Read File\n");
        printf("4. Delete File\n");
        printf("5. List Files\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar(); // Clear newline

        switch (choice) {
            case 1:
                printf("Enter filename: ");
                fgets(filename, MAX_FILENAME_LENGTH, stdin);
                filename[strcspn(filename, "\n")] = '\0'; // Remove newline
                create_file(&fs, filename);
                break;
            case 2:
                printf("Enter filename: ");
                fgets(filename, MAX_FILENAME_LENGTH, stdin);
                filename[strcspn(filename, "\n")] = '\0'; // Remove newline
                printf("Enter content to write: ");
                fgets(content, MAX_FILESIZE, stdin);
                content[strcspn(content, "\n")] = '\0'; // Remove newline
                write_to_file(&fs, filename, content);
                break;
            case 3:
                printf("Enter filename: ");
                fgets(filename, MAX_FILENAME_LENGTH, stdin);
                filename[strcspn(filename, "\n")] = '\0'; // Remove newline
                read_file(&fs, filename);
                break;
            case 4:
                printf("Enter filename: ");
                fgets(filename, MAX_FILENAME_LENGTH, stdin);
                filename[strcspn(filename, "\n")] = '\0'; // Remove newline
                delete_file(&fs, filename);
                break;
            case 5:
                list_files(&fs);
                break;
            case 6:
                printf("Exiting the program.\n");
                exit(0);
            default:
                printf("Invalid choice. Please try again.\n");
                break;
        }
    }
    
    return 0;
}