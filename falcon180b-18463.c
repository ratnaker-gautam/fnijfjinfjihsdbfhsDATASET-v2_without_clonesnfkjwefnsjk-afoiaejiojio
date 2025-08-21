//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define MAX_FILE_NAME_LENGTH 50

typedef struct {
    char name[MAX_FILE_NAME_LENGTH];
    int size;
    int is_deleted;
} File;

File files[MAX_FILES];
int num_files = 0;

void create_file(char *name, int size) {
    if (num_files >= MAX_FILES) {
        printf("Error: Maximum number of files reached.\n");
        return;
    }

    int i;
    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0) {
            printf("Error: File already exists.\n");
            return;
        }
    }

    strcpy(files[num_files].name, name);
    files[num_files].size = size;
    files[num_files].is_deleted = 0;

    num_files++;
}

void delete_file(char *name) {
    int i;
    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0) {
            files[i].is_deleted = 1;
            printf("File '%s' deleted.\n", name);
            return;
        }
    }

    printf("Error: File not found.\n");
}

void list_files() {
    printf("File list:\n");
    int i;
    for (i = 0; i < num_files; i++) {
        if (files[i].is_deleted == 0) {
            printf("- %s (%d bytes)\n", files[i].name, files[i].size);
        }
    }
}

int main() {
    int choice;

    do {
        printf("1. Create file\n");
        printf("2. Delete file\n");
        printf("3. List files\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            char name[MAX_FILE_NAME_LENGTH];
            int size;
            printf("Enter file name: ");
            scanf("%s", name);
            printf("Enter file size: ");
            scanf("%d", &size);
            create_file(name, size);
            break;

        case 2:
            char del_name[MAX_FILE_NAME_LENGTH];
            printf("Enter file name to delete: ");
            scanf("%s", del_name);
            delete_file(del_name);
            break;

        case 3:
            list_files();
            break;

        case 4:
            printf("Exiting...\n");
            break;

        default:
            printf("Invalid choice.\n");
        }
    } while (choice!= 4);

    return 0;
}