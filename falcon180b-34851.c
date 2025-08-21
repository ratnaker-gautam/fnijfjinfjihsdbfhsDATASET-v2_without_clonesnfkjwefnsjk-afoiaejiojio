//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define MAX_FILE_NAME 30
#define MAX_FILE_SIZE 100

typedef struct {
    char name[MAX_FILE_NAME];
    char content[MAX_FILE_SIZE];
    int size;
} File;

void create_file(File* file, char* name) {
    strcpy(file->name, name);
    file->size = 0;
    strcpy(file->content, "");
}

void open_file(File* file, char* name) {
    int i;
    for (i = 0; i < MAX_FILES; i++) {
        if (strcmp(file[i].name, name) == 0) {
            printf("File already exists!\n");
            return;
        }
    }
    create_file(&file[i], name);
    printf("File created successfully!\n");
}

void write_file(File* file, char* content) {
    int new_size = strlen(content);
    if (new_size + file->size > MAX_FILE_SIZE) {
        printf("File is full!\n");
        return;
    }
    strcat(file->content, content);
    file->size += new_size;
}

void read_file(File* file) {
    printf("%s\n", file->content);
}

void close_file(File* file) {
    printf("File closed successfully!\n");
}

int main() {
    File file[MAX_FILES];
    int choice, i;

    for (i = 0; i < MAX_FILES; i++) {
        create_file(&file[i], "");
    }

    while (1) {
        printf("\n1. Create file\n2. Open file\n3. Write file\n4. Read file\n5. Close file\n6. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter file name: ");
                scanf("%s", file[0].name);
                open_file(file, file[0].name);
                break;
            case 2:
                printf("Enter file name: ");
                scanf("%s", file[0].name);
                open_file(file, file[0].name);
                break;
            case 3:
                printf("Enter content: ");
                scanf("%s", file[0].content);
                write_file(file, file[0].content);
                break;
            case 4:
                read_file(file);
                break;
            case 5:
                close_file(file);
                break;
            case 6:
                exit(0);
            default:
                printf("Invalid choice!\n");
        }
    }

    return 0;
}