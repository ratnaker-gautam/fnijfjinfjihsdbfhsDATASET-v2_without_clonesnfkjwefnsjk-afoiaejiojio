//GEMINI-pro DATASET v1.0 Category: File Backup System ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_FILES 100
#define MAX_FILE_SIZE 1024

typedef struct {
    char name[MAX_FILE_SIZE];
    char data[MAX_FILE_SIZE];
    size_t size;
} File;

File files[MAX_FILES];
int numFiles = 0;

void addFile(char *name, char *data, size_t size) {
    if (numFiles == MAX_FILES) {
        printf("Error: Maximum number of files reached.\n");
        return;
    }

    strcpy(files[numFiles].name, name);
    strcpy(files[numFiles].data, data);
    files[numFiles].size = size;

    numFiles++;
}

void printFiles() {
    for (int i = 0; i < numFiles; i++) {
        printf("File %d:\n", i);
        printf("Name: %s\n", files[i].name);
        printf("Data: %s\n", files[i].data);
        printf("Size: %zu\n\n", files[i].size);
    }
}

void backupFiles() {
    FILE *f = fopen("backup.bin", "wb");
    if (f == NULL) {
        printf("Error: Could not open backup file.\n");
        return;
    }

    fwrite(&numFiles, sizeof(int), 1, f);
    for (int i = 0; i < numFiles; i++) {
        fwrite(&files[i].name, sizeof(char), MAX_FILE_SIZE, f);
        fwrite(&files[i].data, sizeof(char), MAX_FILE_SIZE, f);
        fwrite(&files[i].size, sizeof(size_t), 1, f);
    }

    fclose(f);
}

void restoreFiles() {
    FILE *f = fopen("backup.bin", "rb");
    if (f == NULL) {
        printf("Error: Could not open backup file.\n");
        return;
    }

    fread(&numFiles, sizeof(int), 1, f);
    for (int i = 0; i < numFiles; i++) {
        fread(&files[i].name, sizeof(char), MAX_FILE_SIZE, f);
        fread(&files[i].data, sizeof(char), MAX_FILE_SIZE, f);
        fread(&files[i].size, sizeof(size_t), 1, f);
    }

    fclose(f);
}

int main() {
    // Add some files to the system.
    addFile("file1.txt", "This is file 1.", 13);
    addFile("file2.txt", "This is file 2.", 13);
    addFile("file3.txt", "This is file 3.", 13);

    // Print the files.
    printFiles();

    // Backup the files.
    backupFiles();

    // Restore the files.
    restoreFiles();

    // Print the files again.
    printFiles();

    return 0;
}