//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: scalable
#include<stdio.h>
#include<stdlib.h>
#include<string.h>

#define MAX_FILE_NAME_LENGTH 100
#define MAX_FILE_SIZE 10000

typedef struct {
    char filename[MAX_FILE_NAME_LENGTH];
    int filesize;
    char filecontent[MAX_FILE_SIZE];
} File;

void initialize(File* file) {
    strcpy(file->filename, "");
    file->filesize = 0;
    memset(file->filecontent, 0, MAX_FILE_SIZE);
}

int main() {
    int choice;
    char filename[MAX_FILE_NAME_LENGTH];
    File file;

    initialize(&file);

    do {
        printf("1. Create File\n");
        printf("2. Open File\n");
        printf("3. Write File\n");
        printf("4. Read File\n");
        printf("5. Close File\n");
        printf("6. Exit\n");

        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1:
                printf("Enter the filename: ");
                scanf("%s", filename);
                strcpy(file.filename, filename);
                break;
            case 2:
                printf("File opened successfully!\n");
                break;
            case 3:
                printf("Enter the content to write: ");
                fgets(file.filecontent, MAX_FILE_SIZE, stdin);
                file.filesize = strlen(file.filecontent);
                break;
            case 4:
                printf("File content: %s\n", file.filecontent);
                break;
            case 5:
                printf("File closed successfully!\n");
                break;
            case 6:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice!\n");
        }

    } while(choice!= 6);

    return 0;
}