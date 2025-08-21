//Falcon-180B DATASET v1.0 Category: File Synchronizer ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILE_NAME_SIZE 1000
#define MAX_FILE_SIZE 1000000
#define MAX_FILES 1000
#define MAX_DIRECTORIES 1000

typedef struct {
    char name[MAX_FILE_NAME_SIZE];
    int size;
} File;

typedef struct {
    char name[MAX_FILE_NAME_SIZE];
    int numFiles;
    File files[MAX_FILES];
} Directory;

Directory directories[MAX_DIRECTORIES];
int numDirectories;
int numFiles;

void addDirectory(char *name) {
    directories[numDirectories].name[0] = '\0';
    strcat(directories[numDirectories].name, name);

    directories[numDirectories].numFiles = 0;

    numDirectories++;

    printf("Directory added: %s\n", name);
}

void addFile(char *name, int size) {
    strcpy(directories[numDirectories-1].files[numFiles].name, name);
    directories[numDirectories-1].files[numFiles].size = size;

    numFiles++;
}

void syncDirectories() {
    for (int i = 0; i < numDirectories; i++) {
        printf("Syncing directory: %s\n", directories[i].name);

        for (int j = 0; j < directories[i].numFiles; j++) {
            char fileName[MAX_FILE_NAME_SIZE];
            sprintf(fileName, "%s/%s", directories[i].name, directories[i].files[j].name);

            FILE *file = fopen(fileName, "w");

            if (file == NULL) {
                printf("Error: Could not create file %s\n", fileName);
                exit(1);
            }

            fwrite(directories[i].files[j].name, 1, strlen(directories[i].files[j].name), file);
            fwrite(&directories[i].files[j].size, 1, sizeof(int), file);

            fclose(file);
        }
    }
}

int main() {
    char input[MAX_FILE_NAME_SIZE];

    printf("Welcome to the File Synchronizer!\n");

    while (1) {
        printf("\nEnter command (add directory, add file, sync): ");
        scanf("%s", input);

        if (strcmp(input, "add directory") == 0) {
            char directoryName[MAX_FILE_NAME_SIZE];
            printf("Enter directory name: ");
            scanf("%s", directoryName);

            addDirectory(directoryName);
        } else if (strcmp(input, "add file") == 0) {
            char fileName[MAX_FILE_NAME_SIZE];
            int fileSize;

            printf("Enter file name: ");
            scanf("%s", fileName);

            printf("Enter file size (in bytes): ");
            scanf("%d", &fileSize);

            addFile(fileName, fileSize);
        } else if (strcmp(input, "sync") == 0) {
            syncDirectories();
        } else {
            printf("Invalid command.\n");
        }
    }

    return 0;
}