//GPT-4o-mini DATASET v1.0 Category: File system simulation ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 10
#define MAX_FILENAME 256
#define MAX_CONTENT 1024

typedef struct {
    char name[MAX_FILENAME];
    char content[MAX_CONTENT];
    int size;
    int is_used;
} File;

typedef struct {
    File files[MAX_FILES];
    int file_count;
} FileSystem;

void init(FileSystem *fs) {
    fs->file_count = 0;
    for (int i = 0; i < MAX_FILES; i++) {
        fs->files[i].is_used = 0;
    }
}

void create_file(FileSystem *fs) {
    if (fs->file_count >= MAX_FILES) {
        printf("Error: File limit reached\n");
        return;
    }

    File new_file;
    printf("Enter filename: ");
    scanf("%s", new_file.name);
    printf("Enter file content: ");
    getchar(); // to flush the newline
    fgets(new_file.content, MAX_CONTENT, stdin);
    new_file.size = strlen(new_file.content);
    new_file.is_used = 1;

    fs->files[fs->file_count] = new_file;
    fs->file_count++;
    printf("File '%s' created successfully\n", new_file.name);
}

void read_file(FileSystem *fs) {
    char filename[MAX_FILENAME];
    printf("Enter filename to read: ");
    scanf("%s", filename);
    
    for (int i = 0; i < fs->file_count; i++) {
        if (fs->files[i].is_used && strcmp(fs->files[i].name, filename) == 0) {
            printf("Content of file '%s':\n%s", fs->files[i].name, fs->files[i].content);
            return;
        }
    }
    printf("Error: File not found\n");
}

void delete_file(FileSystem *fs) {
    char filename[MAX_FILENAME];
    printf("Enter filename to delete: ");
    scanf("%s", filename);
    
    for (int i = 0; i < fs->file_count; i++) {
        if (fs->files[i].is_used && strcmp(fs->files[i].name, filename) == 0) {
            fs->files[i].is_used = 0; 
            printf("File '%s' deleted successfully\n", fs->files[i].name);
            return;
        }
    }
    printf("Error: File not found\n");
}

void list_files(FileSystem *fs) {
    printf("Files in the system:\n");
    for (int i = 0; i < fs->file_count; i++) {
        if (fs->files[i].is_used) {
            printf("- %s (Size: %d bytes)\n", fs->files[i].name, fs->files[i].size);
        }
    }
}

void display_options() {
    printf("Options:\n");
    printf("1. Create File\n");
    printf("2. Read File\n");
    printf("3. Delete File\n");
    printf("4. List Files\n");
    printf("5. Exit\n");
}

int main() {
    FileSystem fs;
    init(&fs);

    int choice;
    while (1) {
        display_options();
        printf("Choose an option: ");
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                create_file(&fs);
                break;
            case 2:
                read_file(&fs);
                break;
            case 3:
                delete_file(&fs);
                break;
            case 4:
                list_files(&fs);
                break;
            case 5:
                printf("Exiting the file system simulation...\n");
                exit(0);
            default:
                printf("Invalid option, please try again.\n");
        }
    }
    
    return 0;
}