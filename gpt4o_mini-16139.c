//GPT-4o-mini DATASET v1.0 Category: File system simulation ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define FILENAME_SIZE 50

typedef struct {
    char name[FILENAME_SIZE];
    int is_used;
} File;

typedef struct {
    File files[MAX_FILES];
    int count;
} Directory;

void initialize_directory(Directory *dir) {
    dir->count = 0;
    for (int i = 0; i < MAX_FILES; i++) {
        dir->files[i].is_used = 0;
    }
}

void create_file(Directory *dir, const char *filename) {
    if (dir->count >= MAX_FILES) {
        printf("Oh no! The directory is full, can't create more files.\n");
        return;
    }
    for (int i = 0; i < dir->count; i++) {
        if (strcmp(dir->files[i].name, filename) == 0) {
            printf("Oops! The file '%s' already exists.\n", filename);
            return;
        }
    }
    strcpy(dir->files[dir->count].name, filename);
    dir->files[dir->count].is_used = 1;
    dir->count++;
    printf("Yay! File '%s' created successfully!\n", filename);
}

void delete_file(Directory *dir, const char *filename) {
    for (int i = 0; i < dir->count; i++) {
        if (strcmp(dir->files[i].name, filename) == 0) {
            dir->files[i].is_used = 0;
            printf("Hooray! File '%s' deleted successfully!\n", filename);
            return;
        }
    }
    printf("Oh no! File '%s' does not exist!\n", filename);
}

void list_files(Directory *dir) {
    if (dir->count == 0) {
        printf("The directory is empty! Time for some file creation magic!\n");
        return;
    }
    printf("Here are the happy files in the directory:\n");
    for (int i = 0; i < dir->count; i++) {
        if (dir->files[i].is_used) {
            printf("- %s\n", dir->files[i].name);
        }
    }
}

void show_menu() {
    printf("\nWelcome to the Happy File System!\n");
    printf("1. Create a file\n");
    printf("2. Delete a file\n");
    printf("3. List files\n");
    printf("4. Exit\n");
    printf("Choose an option (1-4): ");
}

int main() {
    Directory myDirectory;
    initialize_directory(&myDirectory);
    
    int choice;
    char filename[FILENAME_SIZE];

    while (1) {
        show_menu();
        scanf("%d", &choice);
        getchar();  // consume the newline character

        switch (choice) {
            case 1:
                printf("Enter the name of the file to create: ");
                fgets(filename, FILENAME_SIZE, stdin);
                filename[strcspn(filename, "\n")] = 0;  // remove newline
                create_file(&myDirectory, filename);
                break;
            case 2:
                printf("Enter the name of the file to delete: ");
                fgets(filename, FILENAME_SIZE, stdin);
                filename[strcspn(filename, "\n")] = 0;  // remove newline
                delete_file(&myDirectory, filename);
                break;
            case 3:
                list_files(&myDirectory);
                break;
            case 4:
                printf("Thanks for using the Happy File System! Have a great day!\n");
                exit(0);
            default:
                printf("Oops! Please choose a valid option (1-4).\n");
        }
    }

    return 0;
}