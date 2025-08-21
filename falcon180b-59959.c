//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_FILE_NAME_LEN 100
#define MAX_FILE_CONTENTS_LEN 1000

typedef struct {
    char name[MAX_FILE_NAME_LEN];
    char contents[MAX_FILE_CONTENTS_LEN];
    int size;
} File;

int main() {
    int num_files, i;
    File files[10];
    char command[100];
    char filename[MAX_FILE_NAME_LEN];

    // Initialize all files to empty
    for (i = 0; i < 10; i++) {
        strcpy(files[i].name, "");
        strcpy(files[i].contents, "");
        files[i].size = 0;
    }

    num_files = 0;

    while (1) {
        printf("Enter command: ");
        scanf("%s", command);

        if (strcmp(command, "create") == 0) {
            printf("Enter filename: ");
            scanf("%s", filename);

            if (num_files >= 10) {
                printf("Error: Too many files.\n");
            } else {
                strcpy(files[num_files].name, filename);
                printf("File created successfully.\n");
                num_files++;
            }
        } else if (strcmp(command, "delete") == 0) {
            printf("Enter filename: ");
            scanf("%s", filename);

            for (i = 0; i < num_files; i++) {
                if (strcmp(files[i].name, filename) == 0) {
                    strcpy(files[i].name, "");
                    strcpy(files[i].contents, "");
                    files[i].size = 0;
                    printf("File deleted successfully.\n");
                    break;
                }
            }
        } else if (strcmp(command, "write") == 0) {
            printf("Enter filename: ");
            scanf("%s", filename);

            for (i = 0; i < num_files; i++) {
                if (strcmp(files[i].name, filename) == 0) {
                    printf("Enter contents: ");
                    scanf("%s", files[i].contents);
                    files[i].size = strlen(files[i].contents);
                    printf("File written successfully.\n");
                    break;
                }
            }
        } else if (strcmp(command, "read") == 0) {
            printf("Enter filename: ");
            scanf("%s", filename);

            for (i = 0; i < num_files; i++) {
                if (strcmp(files[i].name, filename) == 0) {
                    printf("File contents: %s\n", files[i].contents);
                    break;
                }
            }
        } else {
            printf("Invalid command.\n");
        }
    }

    return 0;
}