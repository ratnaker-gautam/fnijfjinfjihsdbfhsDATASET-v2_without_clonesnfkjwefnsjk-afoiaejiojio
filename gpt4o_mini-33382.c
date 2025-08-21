//GPT-4o-mini DATASET v1.0 Category: File system simulation ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define MAX_FILENAME_LENGTH 100
#define MAX_CONTENT_LENGTH 1024

typedef struct {
    char name[MAX_FILENAME_LENGTH];
    char content[MAX_CONTENT_LENGTH];
} File;

typedef struct {
    File files[MAX_FILES];
    int file_count;
} FileSystem;

void init_file_system(FileSystem* fs) {
    fs->file_count = 0;
}

void create_file(FileSystem* fs, const char* name, const char* content) {
    if (fs->file_count >= MAX_FILES) {
        printf("File system is full. Cannot create more files.\n");
        return;
    }
    strcpy(fs->files[fs->file_count].name, name);
    strcpy(fs->files[fs->file_count].content, content);
    fs->file_count++;
    printf("File '%s' created successfully.\n", name);
}

void delete_file(FileSystem* fs, const char* name) {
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
    printf("File '%s' not found.\n", name);
}

void read_file(FileSystem* fs, const char* name) {
    for (int i = 0; i < fs->file_count; i++) {
        if (strcmp(fs->files[i].name, name) == 0) {
            printf("Contents of file '%s':\n%s\n", name, fs->files[i].content);
            return;
        }
    }
    printf("File '%s' not found.\n", name);
}

void list_files(FileSystem* fs) {
    if (fs->file_count == 0) {
        printf("No files in the system.\n");
        return;
    }
    printf("Files in the system:\n");
    for (int i = 0; i < fs->file_count; i++) {
        printf(" - %s\n", fs->files[i].name);
    }
}

int main() {
    FileSystem fs;
    init_file_system(&fs);

    int choice;
    char filename[MAX_FILENAME_LENGTH];
    char content[MAX_CONTENT_LENGTH];

    while (1) {
        printf("\nFile System Simulation\n");
        printf("1. Create File\n");
        printf("2. Delete File\n");
        printf("3. Read File\n");
        printf("4. List Files\n");
        printf("5. Quit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar();  // Consume trailing newline character

        switch (choice) {
            case 1:
                printf("Enter file name: ");
                fgets(filename, sizeof(filename), stdin);
                filename[strcspn(filename, "\n")] = 0;  // Remove newline
                printf("Enter content: ");
                fgets(content, sizeof(content), stdin);
                content[strcspn(content, "\n")] = 0;  // Remove newline
                create_file(&fs, filename, content);
                break;
            case 2:
                printf("Enter file name to delete: ");
                fgets(filename, sizeof(filename), stdin);
                filename[strcspn(filename, "\n")] = 0;  // Remove newline
                delete_file(&fs, filename);
                break;
            case 3:
                printf("Enter file name to read: ");
                fgets(filename, sizeof(filename), stdin);
                filename[strcspn(filename, "\n")] = 0;  // Remove newline
                read_file(&fs, filename);
                break;
            case 4:
                list_files(&fs);
                break;
            case 5:
                printf("Exiting the program.\n");
                exit(0);
            default:
                printf("Invalid choice! Please choose again.\n");
        }
    }

    return 0;
}