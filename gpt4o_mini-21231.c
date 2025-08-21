//GPT-4o-mini DATASET v1.0 Category: File system simulation ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 10
#define FILENAME_SIZE 50

typedef struct {
    char name[FILENAME_SIZE];
    int is_used;
} File;

typedef struct {
    File files[MAX_FILES];
} FileSystem;

void initialize_file_system(FileSystem *fs) {
    for (int i = 0; i < MAX_FILES; i++) {
        fs->files[i].is_used = 0;
    }
}

void create_file(FileSystem *fs, const char *filename) {
    for (int i = 0; i < MAX_FILES; i++) {
        if (!fs->files[i].is_used) {
            strncpy(fs->files[i].name, filename, FILENAME_SIZE - 1);
            fs->files[i].name[FILENAME_SIZE - 1] = '\0';  // Safety null-termination
            fs->files[i].is_used = 1;
            printf("File '%s' created.\n", fs->files[i].name);
            return;
        }
    }
    printf("Error: File system full, cannot create '%s'.\n", filename);
}

void delete_file(FileSystem *fs, const char *filename) {
    for (int i = 0; i < MAX_FILES; i++) {
        if (fs->files[i].is_used && strcmp(fs->files[i].name, filename) == 0) {
            fs->files[i].is_used = 0;
            printf("File '%s' deleted.\n", filename);
            return;
        }
    }
    printf("Error: File '%s' not found.\n", filename);
}

void list_files(FileSystem *fs) {
    printf("Listing files in file system:\n");
    int found = 0;
    for (int i = 0; i < MAX_FILES; i++) {
        if (fs->files[i].is_used) {
            printf(" - %s\n", fs->files[i].name);
            found = 1;
        }
    }
    if (!found) {
        printf("No files found in file system.\n");
    }
}

void display_menu() {
    printf("\nFile System Menu:\n");
    printf("1. Create file\n");
    printf("2. Delete file\n");
    printf("3. List files\n");
    printf("4. Exit\n");
    printf("Choose an option: ");
}

int main() {
    FileSystem fs;
    char filename[FILENAME_SIZE];
    
    initialize_file_system(&fs);
    
    int choice;
    do {
        display_menu();
        scanf("%d", &choice);
        switch (choice) {
            case 1:
                printf("Enter filename to create: ");
                scanf("%s", filename);
                create_file(&fs, filename);
                break;
            case 2:
                printf("Enter filename to delete: ");
                scanf("%s", filename);
                delete_file(&fs, filename);
                break;
            case 3:
                list_files(&fs);
                break;
            case 4:
                printf("Exiting file system simulation.\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
                break;
        }
    } while (choice != 4);
    
    return 0;
}