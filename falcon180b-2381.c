//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_FILE_NAME_LEN 100
#define MAX_FILE_SIZE 1000000

typedef struct {
    char name[MAX_FILE_NAME_LEN];
    int size;
    char content[MAX_FILE_SIZE];
} File;

void create_file(File *file) {
    printf("Enter file name: ");
    scanf("%s", file->name);
    printf("Enter file size (in bytes): ");
    scanf("%d", &file->size);

    int i;
    for (i = 0; i < file->size; i++) {
        printf("Enter file content (in bytes, 0 to stop): ");
        scanf("%c", &file->content[i]);
        if (file->content[i] == '\0') {
            break;
        }
    }
}

void read_file(File *file) {
    printf("File name: %s\n", file->name);
    printf("File size: %d bytes\n", file->size);
    printf("File content:\n");

    int i;
    for (i = 0; i < file->size; i++) {
        printf("%c", file->content[i]);
    }
    printf("\n");
}

void delete_file(File *file) {
    printf("Deleting file %s...\n", file->name);
}

void rename_file(File *file) {
    printf("Enter new file name: ");
    scanf("%s", file->name);
}

int main() {
    File file;
    char choice;

    do {
        printf("File system simulator\n");
        printf("1. Create file\n");
        printf("2. Read file\n");
        printf("3. Delete file\n");
        printf("4. Rename file\n");
        printf("0. Exit\n");
        printf("Enter your choice: ");
        scanf("%c", &choice);

        switch (choice) {
            case '1':
                create_file(&file);
                break;
            case '2':
                read_file(&file);
                break;
            case '3':
                delete_file(&file);
                break;
            case '4':
                rename_file(&file);
                break;
            case '0':
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice!\n");
        }
    } while (choice!= '0');

    return 0;
}