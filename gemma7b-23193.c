//Gemma-7B DATASET v1.0 Category: File system simulation ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 1024

typedef struct File {
    char name[256];
    struct File* next;
} File;

File* createFile(char* name) {
    File* file = malloc(sizeof(File));
    strcpy(file->name, name);
    file->next = NULL;
    return file;
}

int main() {
    File* root = NULL;
    char command[256];

    printf("Welcome to the Scalable File System Simulator!\n");
    printf("Please enter a command (add, list, remove, exit): ");

    scanf("%s", command);

    while (strcmp(command, "exit") != 0) {
        switch (command[0]) {
            case 'a':
                printf("Enter the file name: ");
                char filename[256];
                scanf("%s", filename);
                uploadFile(root, filename);
                break;
            case 'l':
                listFiles(root);
                break;
            case 'r':
                printf("Enter the file name: ");
                scanf("%s", filename);
                removeFile(root, filename);
                break;
            default:
                printf("Invalid command.\n");
                break;
        }

        printf("Please enter a command (add, list, remove, exit): ");
        scanf("%s", command);
    }

    printf("Exiting the File System Simulator.\n");

    return 0;
}

void uploadFile(File* root, char* name) {
    File* file = createFile(name);
    if (root == NULL) {
        root = file;
    } else {
        file->next = root;
        root = file;
    }
}

void listFiles(File* root) {
    printf("Files:");
    for (File* file = root; file; file = file->next) {
        printf(" %s", file->name);
    }
    printf("\n");
}

void removeFile(File* root, char* name) {
    File* prev = NULL;
    File* current = root;

    while (current && strcmp(current->name, name) != 0) {
        prev = current;
        current = current->next;
    }

    if (current) {
        if (prev) {
            prev->next = current->next;
        } else {
            root = current->next;
        }
        free(current);
    } else {
        printf("File not found.\n");
    }
}