//Falcon-180B DATASET v1.0 Category: File Synchronizer ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILE_SIZE 1000000
#define BUFFER_SIZE 1024

void shapeShift(char* fileName) {
    FILE* file = fopen(fileName, "r");
    if (file == NULL) {
        printf("Error: File not found!\n");
        exit(1);
    }

    char buffer[BUFFER_SIZE];
    int fileSize = 0;
    while (fgets(buffer, BUFFER_SIZE, file)!= NULL) {
        fileSize += strlen(buffer);
        if (fileSize > MAX_FILE_SIZE) {
            printf("Error: File too large!\n");
            exit(1);
        }
    }

    rewind(file);

    char newFileName[strlen(fileName) + 10];
    strcpy(newFileName, fileName);
    strcat(newFileName, ".synced");

    FILE* newFile = fopen(newFileName, "w");
    if (newFile == NULL) {
        printf("Error: Could not create new file!\n");
        exit(1);
    }

    while (fgets(buffer, BUFFER_SIZE, file)!= NULL) {
        int i = 0;
        char* fileContent = malloc(strlen(buffer) + 1);
        strcpy(fileContent, buffer);
        char* syncedContent = malloc(strlen(fileContent) + 1);
        syncedContent[0] = '\0';

        while (fileContent[i]!= '\0') {
            if (fileContent[i] == 'a' || fileContent[i] == 'e' || fileContent[i] == 'i' || fileContent[i] == 'o' || fileContent[i] == 'u') {
                syncedContent[i] = 'A' + (rand() % 5);
            } else {
                syncedContent[i] = fileContent[i];
            }
            i++;
        }

        fprintf(newFile, "%s", syncedContent);
    }

    fclose(file);
    fclose(newFile);

    printf("File synchronized successfully!\n");
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        printf("Usage: %s <file_name>\n", argv[0]);
        exit(1);
    }

    char* fileName = argv[1];
    shapeShift(fileName);

    return 0;
}