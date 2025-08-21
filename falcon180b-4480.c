//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: protected
#include <stdio.h>
#include <stdlib.h>

#define MAX_FILES 100
#define MAX_FILE_SIZE 1024

// File system structure definition
typedef struct {
    char filename[20];
    int size;
    char content[MAX_FILE_SIZE];
} File;

// Protected functions for file system operations
void create_file(File *filesystem, int index, char *filename, int size) {
    strcpy(filesystem[index].filename, filename);
    filesystem[index].size = size;
    for (int i = 0; i < size; i++) {
        filesystem[index].content[i] = '\0';
    }
}

void read_file(File *filesystem, int index) {
    printf("File contents:\n%s\n", filesystem[index].content);
}

void write_file(File *filesystem, int index) {
    printf("Enter file content: ");
    scanf("%[^\n]s", filesystem[index].content);
}

void delete_file(File *filesystem, int index) {
    filesystem[index].filename[0] = '\0';
    filesystem[index].size = 0;
    for (int i = 0; i < MAX_FILE_SIZE; i++) {
        filesystem[index].content[i] = '\0';
    }
}

int main() {
    File filesystem[MAX_FILES];

    // Initialize file system with default values
    for (int i = 0; i < MAX_FILES; i++) {
        strcpy(filesystem[i].filename, "");
        filesystem[i].size = 0;
        for (int j = 0; j < MAX_FILE_SIZE; j++) {
            filesystem[i].content[j] = '\0';
        }
    }

    int choice;
    do {
        printf("\nFile System Operations:\n");
        printf("1. Create File\n2. Read File\n3. Write File\n4. Delete File\n5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            printf("Enter filename: ");
            char filename[20];
            scanf("%s", filename);
            printf("Enter file size: ");
            int size;
            scanf("%d", &size);
            create_file(filesystem, 0, filename, size);
            break;
        case 2:
            read_file(filesystem, 0);
            break;
        case 3:
            write_file(filesystem, 0);
            break;
        case 4:
            delete_file(filesystem, 0);
            break;
        case 5:
            printf("Exiting...\n");
            break;
        default:
            printf("Invalid choice!\n");
        }
    } while (choice!= 5);

    return 0;
}