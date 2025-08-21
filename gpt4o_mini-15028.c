//GPT-4o-mini DATASET v1.0 Category: File system simulation ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define MAX_FILENAME 256
#define MAX_CONTENT 1024

typedef struct {
    char name[MAX_FILENAME];
    char content[MAX_CONTENT];
    int size;
} File;

typedef struct {
    File files[MAX_FILES];
    int file_count;
} FileSystem;

// Function Prototypes
void init_file_system(FileSystem *fs);
void create_file(FileSystem *fs, const char *filename, const char *content);
void delete_file(FileSystem *fs, const char *filename);
void list_files(FileSystem *fs);
void read_file(FileSystem *fs, const char *filename);
void write_file(FileSystem *fs, const char *filename, const char *new_content);
void display_menu();
int find_file(FileSystem *fs, const char *filename);
void clear_input_buffer();

int main() {
    FileSystem fs;
    init_file_system(&fs);
    
    int choice;
    char filename[MAX_FILENAME];
    char content[MAX_CONTENT];
    
    while (1) {
        display_menu();
        scanf("%d", &choice);
        clear_input_buffer(); // To consume newline character

        switch (choice) {
            case 1:
                printf("Enter file name: ");
                fgets(filename, MAX_FILENAME, stdin);
                strtok(filename, "\n"); // Remove newline character
                
                printf("Enter file content: ");
                fgets(content, MAX_CONTENT, stdin);
                strtok(content, "\n");
                
                create_file(&fs, filename, content);
                break;
            case 2:
                printf("Enter file name to delete: ");
                fgets(filename, MAX_FILENAME, stdin);
                strtok(filename, "\n");
                
                delete_file(&fs, filename);
                break;
            case 3:
                list_files(&fs);
                break;
            case 4:
                printf("Enter file name to read: ");
                fgets(filename, MAX_FILENAME, stdin);
                strtok(filename, "\n");
                
                read_file(&fs, filename);
                break;
            case 5:
                printf("Enter file name to write: ");
                fgets(filename, MAX_FILENAME, stdin);
                strtok(filename, "\n");
                
                printf("Enter new content: ");
                fgets(content, MAX_CONTENT, stdin);
                strtok(content, "\n");
                
                write_file(&fs, filename, content);
                break;
            case 6:
                printf("Exiting program.\n");
                exit(0);
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }

    return 0;
}

// Initialize the file system
void init_file_system(FileSystem *fs) {
    fs->file_count = 0;
}

// Create a new file in the file system
void create_file(FileSystem *fs, const char *filename, const char *content) {
    if (fs->file_count >= MAX_FILES) {
        printf("File system is full. Cannot create new file.\n");
        return;
    }
    if (find_file(fs, filename) != -1) {
        printf("File %s already exists. Use a different name.\n", filename);
        return;
    }
    strncpy(fs->files[fs->file_count].name, filename, MAX_FILENAME);
    strncpy(fs->files[fs->file_count].content, content, MAX_CONTENT);
    fs->files[fs->file_count].size = strlen(content);
    fs->file_count++;
    printf("File %s created successfully!\n", filename);
}

// Delete a file from the file system
void delete_file(FileSystem *fs, const char *filename) {
    int index = find_file(fs, filename);
    if (index == -1) {
        printf("File %s not found.\n", filename);
        return;
    }
    for (int i = index; i < fs->file_count - 1; i++) {
        fs->files[i] = fs->files[i + 1]; // Shift files left
    }
    fs->file_count--;
    printf("File %s deleted successfully!\n", filename);
}

// List all files in the file system
void list_files(FileSystem *fs) {
    if (fs->file_count == 0) {
        printf("No files in the file system.\n");
        return;
    }
    printf("Files in the system:\n");
    for (int i = 0; i < fs->file_count; i++) {
        printf("%s (%d bytes)\n", fs->files[i].name, fs->files[i].size);
    }
}

// Read the content of a file
void read_file(FileSystem *fs, const char *filename) {
    int index = find_file(fs, filename);
    if (index == -1) {
        printf("File %s not found.\n", filename);
        return;
    }
    printf("Content of %s:\n%s\n", filename, fs->files[index].content);
}

// Write new content to a file
void write_file(FileSystem *fs, const char *filename, const char *new_content) {
    int index = find_file(fs, filename);
    if (index == -1) {
        printf("File %s not found.\n", filename);
        return;
    }
    strncpy(fs->files[index].content, new_content, MAX_CONTENT);
    fs->files[index].size = strlen(new_content);
    printf("Content of %s updated successfully!\n", filename);
}

// Display the menu for user choices
void display_menu() {
    printf("\n--- Simple File System Menu ---\n");
    printf("1. Create File\n");
    printf("2. Delete File\n");
    printf("3. List Files\n");
    printf("4. Read File\n");
    printf("5. Write File\n");
    printf("6. Exit\n");
    printf("Choose an option: ");
}

// Find a file by its name
int find_file(FileSystem *fs, const char *filename) {
    for (int i = 0; i < fs->file_count; i++) {
        if (strcmp(fs->files[i].name, filename) == 0) {
            return i;
        }
    }
    return -1; // Not found
}

// Clear the input buffer
void clear_input_buffer() {
    while (getchar() != '\n'); // Discard remaining characters in buffer
}