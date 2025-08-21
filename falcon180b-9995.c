//Falcon-180B DATASET v1.0 Category: Data recovery tool ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILE_SIZE 1024 * 1024 * 1024 // 1GB
#define MAX_FILE_NAME_SIZE 1024

typedef struct FileHeader {
    char fileName[MAX_FILE_NAME_SIZE];
    int fileSize;
} FileHeader;

typedef struct Directory {
    int numFiles;
    FileHeader fileHeaders[MAX_FILE_SIZE / sizeof(FileHeader)];
} Directory;

void readDirectory(Directory *dir, FILE *fp) {
    int numFiles = 0;
    FileHeader fileHeader;
    while (fread(&fileHeader, sizeof(fileHeader), 1, fp) == 1) {
        if (numFiles >= MAX_FILE_SIZE / sizeof(FileHeader)) {
            printf("Error: Directory is full.\n");
            exit(1);
        }
        strncpy(dir->fileHeaders[numFiles].fileName, fileHeader.fileName, MAX_FILE_NAME_SIZE - 1);
        dir->fileHeaders[numFiles].fileName[MAX_FILE_NAME_SIZE - 1] = '\0';
        dir->fileHeaders[numFiles].fileSize = fileHeader.fileSize;
        numFiles++;
    }
    dir->numFiles = numFiles;
}

void writeDirectory(Directory *dir, FILE *fp) {
    FileHeader fileHeader;
    for (int i = 0; i < dir->numFiles; i++) {
        strncpy(fileHeader.fileName, dir->fileHeaders[i].fileName, MAX_FILE_NAME_SIZE - 1);
        fileHeader.fileName[MAX_FILE_NAME_SIZE - 1] = '\0';
        fileHeader.fileSize = dir->fileHeaders[i].fileSize;
        fwrite(&fileHeader, sizeof(fileHeader), 1, fp);
    }
}

int main() {
    Directory dir;
    FILE *fp = fopen("my_directory.dat", "rb");
    if (fp == NULL) {
        printf("Error: Directory file not found.\n");
        exit(1);
    }
    readDirectory(&dir, fp);
    fclose(fp);

    fp = fopen("my_directory.dat", "wb");
    if (fp == NULL) {
        printf("Error: Could not open directory file for writing.\n");
        exit(1);
    }
    writeDirectory(&dir, fp);
    fclose(fp);

    return 0;
}