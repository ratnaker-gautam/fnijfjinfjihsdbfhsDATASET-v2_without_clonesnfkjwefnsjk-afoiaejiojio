//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_FILE_NAME_LENGTH 64
#define MAX_FILE_SIZE 1024

typedef struct {
    char name[MAX_FILE_NAME_LENGTH];
    int size;
    char content[MAX_FILE_SIZE];
} File;

int main() {
    File file;
    int i, j, choice, flag;
    char ch;

    // Initialize file system
    strcpy(file.name, "EMPTY");
    file.size = 0;
    for (i = 0; i < MAX_FILE_SIZE; i++) {
        file.content[i] = '\0';
    }

    // Main menu
    do {
        printf("\n\nFile System Simulation\n");
        printf("1. Create file\n");
        printf("2. Delete file\n");
        printf("3. Rename file\n");
        printf("4. View file content\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter file name (max %d characters): ", MAX_FILE_NAME_LENGTH);
                scanf("%s", file.name);
                printf("Enter file size (max %d characters): ", MAX_FILE_SIZE);
                scanf("%s", file.content);
                file.size = strlen(file.content);
                break;
            case 2:
                printf("Enter file name to delete: ");
                scanf("%s", file.name);
                flag = 0;
                for (i = 0; i < strlen(file.name); i++) {
                    if (isalpha(file.name[i])) {
                        flag = 1;
                        break;
                    }
                }
                if (flag == 0) {
                    printf("Invalid file name\n");
                } else {
                    strcpy(file.name, "EMPTY");
                    file.size = 0;
                    for (i = 0; i < MAX_FILE_SIZE; i++) {
                        file.content[i] = '\0';
                    }
                    printf("File deleted successfully\n");
                }
                break;
            case 3:
                printf("Enter old file name: ");
                scanf("%s", file.name);
                printf("Enter new file name: ");
                scanf("%s", file.name);
                break;
            case 4:
                printf("File content:\n%s\n", file.content);
                break;
            case 5:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice\n");
        }

    } while (choice!= 5);

    return 0;
}