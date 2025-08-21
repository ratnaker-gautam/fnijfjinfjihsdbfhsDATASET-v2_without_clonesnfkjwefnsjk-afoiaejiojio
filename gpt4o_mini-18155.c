//GPT-4o-mini DATASET v1.0 Category: File system simulation ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define MAX_FILENAME 255
#define MAX_CONTENT 1024

typedef struct {
    char name[MAX_FILENAME];
    char content[MAX_CONTENT];
    int is_used;
} File;

typedef struct {
    File files[MAX_FILES];
    int file_count;
} FileSystem;

void init_filesystem(FileSystem *fs) {
    fs->file_count = 0;
    for (int i = 0; i < MAX_FILES; i++) {
        fs->files[i].is_used = 0;
    }
}

void create_file(FileSystem *fs) {
    if (fs->file_count >= MAX_FILES) {
        printf("File limit reached! Cannot create more files.\n");
        return;
    }

    char filename[MAX_FILENAME];
    printf("Enter the filename to create: ");
    scanf("%s", filename);

    for (int i = 0; i < fs->file_count; i++) {
        if (strcmp(fs->files[i].name, filename) == 0) {
            printf("File already exists! Use a different name.\n");
            return;
        }
    }

    strncpy(fs->files[fs->file_count].name, filename, MAX_FILENAME);
    printf("Enter the content for the file: ");
    getchar();  // Consume the leftover newline character
    fgets(fs->files[fs->file_count].content, MAX_CONTENT, stdin);
    fs->files[fs->file_count].is_used = 1;
    fs->file_count++;
    printf("File '%s' created successfully!\n", filename);
}

void delete_file(FileSystem *fs) {
    char filename[MAX_FILENAME];
    printf("Enter the filename to delete: ");
    scanf("%s", filename);

    for (int i = 0; i < fs->file_count; i++) {
        if (strcmp(fs->files[i].name, filename) == 0) {
            fs->files[i].is_used = 0;
            printf("File '%s' deleted successfully!\n", filename);
            return;
        }
    }
    printf("File not found!\n");
}

void list_files(FileSystem *fs) {
    printf("Listing all files:\n");
    for (int i = 0; i < fs->file_count; i++) {
        if (fs->files[i].is_used) {
            printf("- %s\n", fs->files[i].name);
        }
    }
}

void read_file(FileSystem *fs) {
    char filename[MAX_FILENAME];
    printf("Enter the filename to read: ");
    scanf("%s", filename);

    for (int i = 0; i < fs->file_count; i++) {
        if (strcmp(fs->files[i].name, filename) == 0) {
            printf("Contents of '%s':\n%s", filename, fs->files[i].content);
            return;
        }
    }
    printf("File not found!\n");
}

void menu() {
    printf("Simple File System Simulation\n");
    printf("1. Create File\n");
    printf("2. Delete File\n");
    printf("3. List Files\n");
    printf("4. Read File\n");
    printf("5. Exit\n");
}

int main() {
    FileSystem fs;
    init_filesystem(&fs);

    int choice;
    while (1) {
        menu();
        printf("Choose an option: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                create_file(&fs);
                break;
            case 2:
                delete_file(&fs);
                break;
            case 3:
                list_files(&fs);
                break;
            case 4:
                read_file(&fs);
                break;
            case 5:
                printf("Exiting the program. Goodbye!\n");
                exit(0);
            default:
                printf("Invalid choice. Please try again.\n");
        }
        printf("\n");
    }

    return 0;
}