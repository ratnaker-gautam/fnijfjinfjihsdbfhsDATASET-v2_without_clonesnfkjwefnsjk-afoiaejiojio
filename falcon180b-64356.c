//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define MAX_FILE_NAME_LENGTH 50

typedef struct {
    char name[MAX_FILE_NAME_LENGTH];
    int size;
    char content[MAX_FILE_NAME_LENGTH];
} File;

int num_files = 0;
File files[MAX_FILES];

void create_file(char* name, int size, char* content) {
    if (num_files >= MAX_FILES) {
        printf("Error: Maximum number of files reached\n");
        return;
    }
    strcpy(files[num_files].name, name);
    files[num_files].size = size;
    strcpy(files[num_files].content, content);
    num_files++;
}

void read_file(char* name) {
    int i;
    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0) {
            printf("File %s:\n%s\n", files[i].name, files[i].content);
            return;
        }
    }
    printf("Error: File not found\n");
}

void delete_file(char* name) {
    int i;
    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0) {
            strcpy(files[i].name, "");
            strcpy(files[i].content, "");
            num_files--;
            return;
        }
    }
    printf("Error: File not found\n");
}

int main() {
    int choice;
    while (1) {
        printf("1. Create file\n2. Read file\n3. Delete file\n4. Exit\n");
        scanf("%d", &choice);
        switch (choice) {
        case 1:
            char name[MAX_FILE_NAME_LENGTH];
            int size;
            char content[MAX_FILE_NAME_LENGTH];
            printf("Enter file name: ");
            scanf("%s", name);
            printf("Enter file size: ");
            scanf("%d", &size);
            printf("Enter file content: ");
            scanf("%s", content);
            create_file(name, size, content);
            break;
        case 2:
            char rname[MAX_FILE_NAME_LENGTH];
            printf("Enter file name: ");
            scanf("%s", rname);
            read_file(rname);
            break;
        case 3:
            char dname[MAX_FILE_NAME_LENGTH];
            printf("Enter file name: ");
            scanf("%s", dname);
            delete_file(dname);
            break;
        case 4:
            exit(0);
        default:
            printf("Error: Invalid choice\n");
        }
    }
    return 0;
}