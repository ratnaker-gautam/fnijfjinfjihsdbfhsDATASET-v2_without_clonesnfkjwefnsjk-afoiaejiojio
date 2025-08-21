//Gemma-7B DATASET v1.0 Category: File system simulation ; Style: single-threaded
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_FILES 10
#define MAX_FILE_NAME_LENGTH 25

typedef struct File {
    char name[MAX_FILE_NAME_LENGTH];
    struct File* next;
} File;

File* createFile(char* name) {
    File* file = (File*)malloc(sizeof(File));
    strcpy(file->name, name);
    file->next = NULL;
    return file;
}

int main() {
    File* root = NULL;
    char command[MAX_FILE_NAME_LENGTH];

    printf("Enter command (create/list/delete/exit): ");
    scanf("%s", command);

    while (strcmp(command, "exit") != 0) {
        switch (command[0]) {
            case 'c':
                printf("Enter file name: ");
                char name[MAX_FILE_NAME_LENGTH];
                scanf("%s", name);
                root = createFile(name);
                break;
            case 'l':
                listFiles(root);
                break;
            case 'd':
                printf("Enter file name: ");
                scanf("%s", name);
                deleteFile(name, root);
                break;
            default:
                printf("Invalid command.\n");
        }

        printf("Enter command (create/list/delete/exit): ");
        scanf("%s", command);
    }

    return 0;
}

void listFiles(File* file) {
    while (file) {
        printf("%s\n", file->name);
        file = file->next;
    }
}

void deleteFile(char* name, File* root) {
    File* previous = NULL;
    File* current = root;

    while (current) {
        if (strcmp(current->name, name) == 0) {
            if (previous) {
                previous->next = current->next;
            } else {
                root = current->next;
            }
            free(current);
            return;
        }
        previous = current;
        current = current->next;
    }

    printf("File not found.\n");
}