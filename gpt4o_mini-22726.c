//GPT-4o-mini DATASET v1.0 Category: File system simulation ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 10
#define FILE_NAME_LENGTH 50
#define FILE_CONTENT_LENGTH 100

typedef struct {
    char name[FILE_NAME_LENGTH];
    char content[FILE_CONTENT_LENGTH];
    int is_empty;
} File;

typedef struct {
    File files[MAX_FILES];
    int file_count;
} FileSystem;

void initialize_file_system(FileSystem *fs) {
    fs->file_count = 0;
    for (int i = 0; i < MAX_FILES; i++) {
        fs->files[i].is_empty = 1;
    }
}

void create_file(FileSystem *fs) {
    if (fs->file_count >= MAX_FILES) {
        printf("The file system is full. Cannot create more files.\n");
        return;
    }
    
    char file_name[FILE_NAME_LENGTH];
    printf("Enter the name of the file to create: ");
    scanf("%s", file_name);
    
    for (int i = 0; i < fs->file_count; i++) {
        if (strcmp(fs->files[i].name, file_name) == 0) {
            printf("File already exists. Please use a different name.\n");
            return;
        }
    }
    
    strcpy(fs->files[fs->file_count].name, file_name);
    fs->files[fs->file_count].is_empty = 0;
    fs->file_count++;
    printf("File '%s' created successfully!\n", file_name);
}

void write_to_file(FileSystem *fs) {
    char file_name[FILE_NAME_LENGTH];
    printf("Enter the name of the file to write to: ");
    scanf("%s", file_name);
    
    for (int i = 0; i < fs->file_count; i++) {
        if (strcmp(fs->files[i].name, file_name) == 0) {
            printf("Enter content to write to file '%s': ", file_name);
            getchar(); // consume newline
            fgets(fs->files[i].content, FILE_CONTENT_LENGTH, stdin);
            printf("Content written to file '%s' successfully!\n", file_name);
            return;
        }
    }
    printf("File '%s' not found.\n", file_name);
}

void read_file(FileSystem *fs) {
    char file_name[FILE_NAME_LENGTH];
    printf("Enter the name of the file to read: ");
    scanf("%s", file_name);
    
    for (int i = 0; i < fs->file_count; i++) {
        if (strcmp(fs->files[i].name, file_name) == 0) {
            printf("Content of file '%s':\n%s", file_name, fs->files[i].content);
            return;
        }
    }
    printf("File '%s' not found.\n", file_name);
}

void delete_file(FileSystem *fs) {
    char file_name[FILE_NAME_LENGTH];
    printf("Enter the name of the file to delete: ");
    scanf("%s", file_name);
    
    for (int i = 0; i < fs->file_count; i++) {
        if (strcmp(fs->files[i].name, file_name) == 0) {
            fs->files[i].is_empty = 1; // mark file as empty
            fs->file_count--;
            printf("File '%s' deleted successfully!\n", file_name);
            return;
        }
    }
    printf("File '%s' not found.\n", file_name);
}

void list_files(FileSystem *fs) {
    printf("Files in the file system:\n");
    for (int i = 0; i < fs->file_count; i++) {
        if (!fs->files[i].is_empty) {
            printf("- %s\n", fs->files[i].name);
        }
    }
}

int main() {
    FileSystem fs;
    initialize_file_system(&fs);
    
    int choice;
    while (1) {
        printf("\nFile System Menu:\n");
        printf("1. Create File\n");
        printf("2. Write to File\n");
        printf("3. Read File\n");
        printf("4. Delete File\n");
        printf("5. List Files\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                create_file(&fs);
                break;
            case 2:
                write_to_file(&fs);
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
                printf("Exiting the file system simulation. Have a peaceful day!\n");
                exit(0);
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }
    return 0;
}