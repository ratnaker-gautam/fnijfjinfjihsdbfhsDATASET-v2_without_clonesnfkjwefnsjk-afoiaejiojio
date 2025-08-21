//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 1000
#define MAX_FILE_NAME_LENGTH 50
#define MAX_FILE_SIZE 1024

// Node structure for linked list
typedef struct node {
    char name[MAX_FILE_NAME_LENGTH];
    int size;
    char data[MAX_FILE_SIZE];
    struct node *next;
} Node;

// Directory structure for file system
typedef struct directory {
    Node *files[MAX_FILES];
    int num_files;
} Directory;

// Create a new directory
Directory *create_directory() {
    Directory *dir = malloc(sizeof(Directory));
    if (dir == NULL) {
        printf("Error: Unable to create directory\n");
        exit(1);
    }
    dir->num_files = 0;
    for (int i = 0; i < MAX_FILES; i++) {
        dir->files[i] = NULL;
    }
    return dir;
}

// Create a new file
Node *create_file(char *name, int size) {
    Node *file = malloc(sizeof(Node));
    if (file == NULL) {
        printf("Error: Unable to create file\n");
        exit(1);
    }
    strcpy(file->name, name);
    file->size = size;
    return file;
}

// Add a file to the directory
void add_file(Directory *dir, Node *file) {
    for (int i = 0; i < MAX_FILES; i++) {
        if (dir->files[i] == NULL) {
            dir->files[i] = file;
            dir->num_files++;
            return;
        }
    }
    printf("Error: Directory is full\n");
    exit(1);
}

// Remove a file from the directory
void remove_file(Directory *dir, char *name) {
    for (int i = 0; i < MAX_FILES; i++) {
        if (dir->files[i]!= NULL && strcmp(dir->files[i]->name, name) == 0) {
            free(dir->files[i]);
            dir->files[i] = NULL;
            dir->num_files--;
            return;
        }
    }
    printf("Error: File not found\n");
    exit(1);
}

// List all files in the directory
void list_files(Directory *dir) {
    printf("Files:\n");
    for (int i = 0; i < MAX_FILES; i++) {
        if (dir->files[i]!= NULL) {
            printf("%s\n", dir->files[i]->name);
        }
    }
}

// Main function
int main() {
    Directory *root = create_directory();
    char command[100];
    while (1) {
        printf("Enter command (create/delete/list/exit): ");
        scanf("%s", command);
        if (strcmp(command, "create") == 0) {
            char name[MAX_FILE_NAME_LENGTH];
            int size;
            printf("Enter file name: ");
            scanf("%s", name);
            printf("Enter file size: ");
            scanf("%d", &size);
            Node *file = create_file(name, size);
            add_file(root, file);
        } else if (strcmp(command, "delete") == 0) {
            char name[MAX_FILE_NAME_LENGTH];
            printf("Enter file name: ");
            scanf("%s", name);
            remove_file(root, name);
        } else if (strcmp(command, "list") == 0) {
            list_files(root);
        } else if (strcmp(command, "exit") == 0) {
            break;
        } else {
            printf("Invalid command\n");
        }
    }
    return 0;
}