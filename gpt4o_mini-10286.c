//GPT-4o-mini DATASET v1.0 Category: File system simulation ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define FILENAME_LEN 50
#define FILE_CONTENT_LEN 256

typedef struct {
    char name[FILENAME_LEN];
    char content[FILE_CONTENT_LEN];
    int is_used;
} File;

typedef struct {
    File files[MAX_FILES];
    int file_count;
} FileSystem;

void initialize_file_system(FileSystem *fs) {
    fs->file_count = 0;
    for (int i = 0; i < MAX_FILES; i++) {
        fs->files[i].is_used = 0;
    }
}

void create_file(FileSystem *fs) {
    if (fs->file_count >= MAX_FILES) {
        printf("File system is full! Cannot create more files.\n");
        return;
    }
    char filename[FILENAME_LEN];
    printf("Enter the filename to create: ");
    scanf("%s", filename);

    for (int i = 0; i < fs->file_count; i++) {
        if (strcmp(fs->files[i].name, filename) == 0) {
            printf("File already exists!\n");
            return;
        }
    }

    strcpy(fs->files[fs->file_count].name, filename);
    fs->files[fs->file_count].is_used = 1;
    printf("File '%s' created successfully!\n", filename);
    fs->file_count++;
}

void write_file(FileSystem *fs) {
    char filename[FILENAME_LEN];
    printf("Enter the filename to write to: ");
    scanf("%s", filename);

    for (int i = 0; i < fs->file_count; i++) {
        if (strcmp(fs->files[i].name, filename) == 0) {
            printf("Enter content: ");
            scanf(" %[^\n]", fs->files[i].content);
            printf("Content written to file '%s' successfully!\n", filename);
            return;
        }
    }
    
    printf("File not found!\n");
}

void read_file(FileSystem *fs) {
    char filename[FILENAME_LEN];
    printf("Enter the filename to read from: ");
    scanf("%s", filename);

    for (int i = 0; i < fs->file_count; i++) {
        if (strcmp(fs->files[i].name, filename) == 0) {
            printf("Content of file '%s': %s\n", filename, fs->files[i].content);
            return;
        }
    }

    printf("File not found!\n");
}

void delete_file(FileSystem *fs) {
    char filename[FILENAME_LEN];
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
    if (fs->file_count == 0) {
        printf("No files in the system.\n");
        return;
    }
    printf("Files in the system:\n");
    for (int i = 0; i < fs->file_count; i++) {
        if (fs->files[i].is_used) {
            printf(" - %s\n", fs->files[i].name);
        }
    }
}

void display_menu() {
    printf("\n***** File System Simulation *****\n");
    printf("1. Create File\n");
    printf("2. Write to File\n");
    printf("3. Read File\n");
    printf("4. Delete File\n");
    printf("5. List Files\n");
    printf("6. Exit\n");
    printf("**********************************\n");
    printf("Choose an option: ");
}

int main() {
    FileSystem fs;
    initialize_file_system(&fs);
    int choice;

    do {
        display_menu();
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                create_file(&fs);
                break;
            case 2:
                write_file(&fs);
                break;
            case 3:
                read_file(&fs);
                break;
            case 4:
                delete_file(&fs);
                break;
            case 5:
                list_files(&fs);
                break;
            case 6:
                printf("Exiting File System Simulation. Goodbye!\n");
                break;
            default:
                printf("Invalid choice! Please try again.\n");
        }
    } while (choice != 6);

    return 0;
}