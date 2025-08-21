//GPT-4o-mini DATASET v1.0 Category: File system simulation ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 10
#define MAX_FILENAME_LENGTH 50
#define MAX_FILESIZE 1024

typedef struct {
    char name[MAX_FILENAME_LENGTH];
    char content[MAX_FILESIZE];
    int size;
    int is_empty;
} File;

typedef struct {
    File files[MAX_FILES];
    int file_count;
} FileSystem;

void init_file_system(FileSystem *fs) {
    fs->file_count = 0;
    for (int i = 0; i < MAX_FILES; i++) {
        fs->files[i].is_empty = 1;
    }
}

void create_file(FileSystem *fs, const char *name) {
    if (fs->file_count >= MAX_FILES) {
        printf("File system is full. Cannot create new file.\n");
        return;
    }
    for (int i = 0; i < fs->file_count; i++) {
        if (strcmp(fs->files[i].name, name) == 0) {
            printf("File '%s' already exists.\n", name);
            return;
        }
    }
    strcpy(fs->files[fs->file_count].name, name);
    fs->files[fs->file_count].size = 0;
    fs->files[fs->file_count].is_empty = 0;
    fs->file_count++;
    printf("File '%s' created successfully.\n", name);
}

void write_to_file(FileSystem *fs, const char *name, const char *content) {
    for (int i = 0; i < fs->file_count; i++) {
        if (strcmp(fs->files[i].name, name) == 0) {
            if (fs->files[i].size + strlen(content) < MAX_FILESIZE) {
                strcat(fs->files[i].content, content);
                fs->files[i].size += strlen(content);
                printf("Wrote to file '%s'.\n", name);
            } else {
                printf("Not enough space to write to file '%s'.\n", name);
            }
            return;
        }
    }
    printf("File '%s' not found.\n", name);
}

void read_file(FileSystem *fs, const char *name) {
    for (int i = 0; i < fs->file_count; i++) {
        if (strcmp(fs->files[i].name, name) == 0) {
            printf("Contents of '%s': %s\n", name, fs->files[i].content);
            return;
        }
    }
    printf("File '%s' not found.\n", name);
}

void delete_file(FileSystem *fs, const char *name) {
    for (int i = 0; i < fs->file_count; i++) {
        if (strcmp(fs->files[i].name, name) == 0) {
            fs->files[i].is_empty = 1;
            fs->files[i].content[0] = '\0';
            fs->files[i].size = 0;
            printf("File '%s' deleted successfully.\n", name);
            return;
        }
    }
    printf("File '%s' not found.\n", name);
}

void list_files(FileSystem *fs) {
    printf("Files in the system:\n");
    for (int i = 0; i < fs->file_count; i++) {
        if (!fs->files[i].is_empty) {
            printf("- %s (Size: %d bytes)\n", fs->files[i].name, fs->files[i].size);
        }
    }
}

void display_menu() {
    printf("File System Menu:\n");
    printf("1. Create File\n");
    printf("2. Write to File\n");
    printf("3. Read File\n");
    printf("4. Delete File\n");
    printf("5. List Files\n");
    printf("6. Exit\n");
}

int main() {
    FileSystem fs;
    init_file_system(&fs);
    char input_name[MAX_FILENAME_LENGTH];
    char input_content[MAX_FILESIZE];
    int choice;

    while (1) {
        display_menu();
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar(); // to consume newline character

        switch (choice) {
            case 1:
                printf("Enter file name to create: ");
                fgets(input_name, MAX_FILENAME_LENGTH, stdin);
                input_name[strcspn(input_name, "\n")] = 0; // Remove newline
                create_file(&fs, input_name);
                break;
            case 2:
                printf("Enter file name to write to: ");
                fgets(input_name, MAX_FILENAME_LENGTH, stdin);
                input_name[strcspn(input_name, "\n")] = 0; // Remove newline
                printf("Enter content to write: ");
                fgets(input_content, MAX_FILESIZE, stdin);
                input_content[strcspn(input_content, "\n")] = 0; // Remove newline
                write_to_file(&fs, input_name, input_content);
                break;
            case 3:
                printf("Enter file name to read: ");
                fgets(input_name, MAX_FILENAME_LENGTH, stdin);
                input_name[strcspn(input_name, "\n")] = 0; // Remove newline
                read_file(&fs, input_name);
                break;
            case 4:
                printf("Enter file name to delete: ");
                fgets(input_name, MAX_FILENAME_LENGTH, stdin);
                input_name[strcspn(input_name, "\n")] = 0; // Remove newline
                delete_file(&fs, input_name);
                break;
            case 5:
                list_files(&fs);
                break;
            case 6:
                printf("Exiting...\n");
                exit(0);
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }

    return 0;
}