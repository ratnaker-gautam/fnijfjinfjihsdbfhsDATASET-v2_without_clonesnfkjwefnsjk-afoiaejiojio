//GPT-4o-mini DATASET v1.0 Category: File system simulation ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define MAX_FILENAME 50
#define MAX_CONTENT 256

typedef struct {
    char name[MAX_FILENAME];
    char content[MAX_CONTENT];
    int size;
} File;

typedef struct {
    File *files[MAX_FILES];
    int file_count;
} FileSystem;

// Function prototypes
FileSystem* create_file_system();
void delete_file_system(FileSystem *fs);
int create_file(FileSystem *fs, const char *filename, const char *content);
int delete_file(FileSystem *fs, const char *filename);
File* find_file(FileSystem *fs, const char *filename);
void print_file_system(FileSystem *fs);
void print_file(File *file);

int main() {
    int choice;
    char filename[MAX_FILENAME], content[MAX_CONTENT];
    FileSystem *fs = create_file_system();

    if (fs == NULL) {
        fprintf(stderr, "Error could not create file system.\n");
        return EXIT_FAILURE;
    }

    do {
        printf("\n--- File System Simulation ---\n");
        printf("1. Create File\n");
        printf("2. Delete File\n");
        printf("3. List Files\n");
        printf("4. Exit\n");
        printf("Choose an option: ");
        scanf("%d", &choice);
        getchar(); // To consume the newline character

        switch (choice) {
            case 1:
                printf("Enter filename: ");
                fgets(filename, MAX_FILENAME, stdin);
                filename[strcspn(filename, "\n")] = 0; // Remove newline
                
                printf("Enter file content: ");
                fgets(content, MAX_CONTENT, stdin);
                content[strcspn(content, "\n")] = 0; // Remove newline

                if (create_file(fs, filename, content) == 0) {
                    printf("File created successfully: %s\n", filename);
                } else {
                    printf("Error: Could not create file.\n");
                }
                break;

            case 2:
                printf("Enter filename to delete: ");
                fgets(filename, MAX_FILENAME, stdin);
                filename[strcspn(filename, "\n")] = 0; // Remove newline

                if (delete_file(fs, filename) == 0) {
                    printf("File deleted successfully: %s\n", filename);
                } else {
                    printf("Error: Could not delete file.\n");
                }
                break;

            case 3:
                print_file_system(fs);
                break;

            case 4:
                printf("Exiting...\n");
                break;

            default:
                printf("Invalid option. Please try again.\n");
        }

    } while (choice != 4);

    delete_file_system(fs);
    return EXIT_SUCCESS;
}

FileSystem* create_file_system() {
    FileSystem *fs = (FileSystem *) malloc(sizeof(FileSystem));
    if (!fs) return NULL;

    fs->file_count = 0;
    for (int i = 0; i < MAX_FILES; i++) {
        fs->files[i] = NULL;
    }
    return fs;
}

void delete_file_system(FileSystem *fs) {
    for (int i = 0; i < fs->file_count; i++) {
        free(fs->files[i]);
    }
    free(fs);
}

int create_file(FileSystem *fs, const char *filename, const char *content) {
    if (fs->file_count >= MAX_FILES) {
        return -1; // No more space
    }

    File *new_file = (File *) malloc(sizeof(File));
    if (!new_file) return -1;

    strncpy(new_file->name, filename, MAX_FILENAME);
    strncpy(new_file->content, content, MAX_CONTENT);
    new_file->size = strlen(content);
    
    fs->files[fs->file_count++] = new_file;
    return 0; // Success
}

int delete_file(FileSystem *fs, const char *filename) {
    for (int i = 0; i < fs->file_count; i++) {
        if (strcmp(fs->files[i]->name, filename) == 0) {
            free(fs->files[i]);
            fs->files[i] = fs->files[--fs->file_count]; // Move the last file to the current position
            return 0; // Success
        }
    }
    return -1; // File not found
}

File* find_file(FileSystem *fs, const char *filename) {
    for (int i = 0; i < fs->file_count; i++) {
        if (strcmp(fs->files[i]->name, filename) == 0) {
            return fs->files[i];
        }
    }
    return NULL; // Not found
}

void print_file_system(FileSystem *fs) {
    printf("Current files in the system:\n");
    for (int i = 0; i < fs->file_count; i++) {
        print_file(fs->files[i]);
    }
}

void print_file(File *file) {
    printf("Filename: %s, Size: %d bytes\n", file->name, file->size);
}