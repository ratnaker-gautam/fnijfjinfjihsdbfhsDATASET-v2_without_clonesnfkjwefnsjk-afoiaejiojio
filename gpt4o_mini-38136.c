//GPT-4o-mini DATASET v1.0 Category: File system simulation ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define FILE_NAME_LENGTH 50
#define FILE_CONTENT_LENGTH 256
#define MAX_FILES 100

typedef struct {
    char name[FILE_NAME_LENGTH];
    char content[FILE_CONTENT_LENGTH];
    int is_active;
} File;

typedef struct {
    File files[MAX_FILES];
    int file_count;
} FileSystem;

void initialize_file_system(FileSystem *fs) {
    fs->file_count = 0;
}

int create_file(FileSystem *fs, const char *name) {
    if (fs->file_count >= MAX_FILES) {
        printf("File limit reached! Cannot create more files.\n");
        return -1;
    }

    strcpy(fs->files[fs->file_count].name, name);
    fs->files[fs->file_count].content[0] = '\0'; // Initialize empty content
    fs->files[fs->file_count].is_active = 1;    // File is active
    fs->file_count++;
    printf("File '%s' created successfully.\n", name);
    return 0;
}

void delete_file(FileSystem *fs, const char *name) {
    for (int i = 0; i < fs->file_count; i++) {
        if (fs->files[i].is_active && strcmp(fs->files[i].name, name) == 0) {
            fs->files[i].is_active = 0; // Deactivate the file
            printf("File '%s' deleted successfully.\n", name);
            return;
        }
    }
    printf("File '%s' not found!\n", name);
}

void write_to_file(FileSystem *fs, const char *name, const char *content) {
    for (int i = 0; i < fs->file_count; i++) {
        if (fs->files[i].is_active && strcmp(fs->files[i].name, name) == 0) {
            strncpy(fs->files[i].content, content, FILE_CONTENT_LENGTH - 1);
            fs->files[i].content[FILE_CONTENT_LENGTH - 1] = '\0'; // Ensure null-termination
            printf("Content written to file '%s'.\n", name);
            return;
        }
    }
    printf("File '%s' not found!\n", name);
}

void read_file(FileSystem *fs, const char *name) {
    for (int i = 0; i < fs->file_count; i++) {
        if (fs->files[i].is_active && strcmp(fs->files[i].name, name) == 0) {
            printf("Contents of file '%s':\n%s\n", name, fs->files[i].content);
            return;
        }
    }
    printf("File '%s' not found!\n", name);
}

void list_files(FileSystem *fs) {
    printf("Listing files:\n");
    for (int i = 0; i < fs->file_count; i++) {
        if (fs->files[i].is_active) {
            printf("- %s\n", fs->files[i].name);
        }
    }
}

int main() {
    FileSystem fs;
    initialize_file_system(&fs);

    int choice;
    char file_name[FILE_NAME_LENGTH];
    char content[FILE_CONTENT_LENGTH];

    while (1) {
        printf("\nFile System Simulation:\n");
        printf("1. Create File\n");
        printf("2. Delete File\n");
        printf("3. Write to File\n");
        printf("4. Read File\n");
        printf("5. List Files\n");
        printf("6. Exit\n");
        printf("Choose an option: ");
        scanf("%d", &choice);
        getchar(); // To consume newline

        switch (choice) {
            case 1:
                printf("Enter the file name: ");
                fgets(file_name, FILE_NAME_LENGTH, stdin);
                file_name[strcspn(file_name, "\n")] = '\0'; // Remove newline
                create_file(&fs, file_name);
                break;
            case 2:
                printf("Enter the file name to delete: ");
                fgets(file_name, FILE_NAME_LENGTH, stdin);
                file_name[strcspn(file_name, "\n")] = '\0'; // Remove newline
                delete_file(&fs, file_name);
                break;
            case 3:
                printf("Enter the file name to write to: ");
                fgets(file_name, FILE_NAME_LENGTH, stdin);
                file_name[strcspn(file_name, "\n")] = '\0'; // Remove newline
                printf("Enter the content: ");
                fgets(content, FILE_CONTENT_LENGTH, stdin);
                content[strcspn(content, "\n")] = '\0'; // Remove newline
                write_to_file(&fs, file_name, content);
                break;
            case 4:
                printf("Enter the file name to read: ");
                fgets(file_name, FILE_NAME_LENGTH, stdin);
                file_name[strcspn(file_name, "\n")] = '\0'; // Remove newline
                read_file(&fs, file_name);
                break;
            case 5:
                list_files(&fs);
                break;
            case 6:
                printf("Exiting the simulation. Goodbye!\n");
                exit(0);
            default:
                printf("Invalid option! Please try again.\n");
        }
    }

    return 0;
}