//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILE_NAME 100
#define MAX_FILE_SIZE 1024

typedef struct {
    char name[MAX_FILE_NAME];
    char content[MAX_FILE_SIZE];
    int size;
} File;

void create_file(File *file, char *name) {
    strcpy(file->name, name);
    file->size = 0;
    file->content[0] = '\0';
}

void write_to_file(File *file, char *content) {
    int i = 0;
    while (i < strlen(content) && file->size < MAX_FILE_SIZE - 1) {
        file->content[file->size++] = content[i++];
    }
    file->content[file->size] = '\0';
}

void read_from_file(File *file, char *buffer) {
    strcpy(buffer, file->content);
}

int main() {
    File file;
    char command[MAX_FILE_NAME];

    create_file(&file, "test.txt");

    while (1) {
        printf("Enter command (create/write/read/exit): ");
        scanf("%s", command);

        if (strcmp(command, "create") == 0) {
            char name[MAX_FILE_NAME];
            printf("Enter file name: ");
            scanf("%s", name);
            create_file(&file, name);
        } else if (strcmp(command, "write") == 0) {
            char content[MAX_FILE_SIZE];
            printf("Enter content: ");
            scanf("%s", content);
            write_to_file(&file, content);
        } else if (strcmp(command, "read") == 0) {
            char buffer[MAX_FILE_SIZE];
            read_from_file(&file, buffer);
            printf("File content: %s\n", buffer);
        } else if (strcmp(command, "exit") == 0) {
            break;
        } else {
            printf("Invalid command\n");
        }
    }

    return 0;
}