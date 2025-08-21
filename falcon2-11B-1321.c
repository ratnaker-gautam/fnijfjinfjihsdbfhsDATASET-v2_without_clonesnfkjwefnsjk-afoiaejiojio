//Falcon2-11B DATASET v1.0 Category: File Synchronizer ; Style: Sherlock Holmes
// Sherlock Holmes File Synchronizer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILE_NAME_LENGTH 100
#define MAX_LINE_LENGTH 1000

struct FileInfo {
    char name[MAX_FILE_NAME_LENGTH];
    char content[MAX_LINE_LENGTH];
    int size;
};

void syncFiles(const char* sourcePath, const char* targetPath) {
    FILE* sourceFile = fopen(sourcePath, "r");
    if (sourceFile == NULL) {
        printf("Error opening source file: %s\n", sourcePath);
        return;
    }

    FILE* targetFile = fopen(targetPath, "w");
    if (targetFile == NULL) {
        printf("Error opening target file: %s\n", targetPath);
        fclose(sourceFile);
        return;
    }

    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, sourceFile)!= NULL) {
        int lineSize = strlen(line);
        if (lineSize > MAX_LINE_LENGTH) {
            lineSize = MAX_LINE_LENGTH;
        }

        fwrite(line, 1, lineSize, targetFile);
        fwrite("\n", 1, 1, targetFile);
    }

    fclose(sourceFile);
    fclose(targetFile);
}

int main() {
    const char* sourcePath = "source.txt";
    const char* targetPath = "target.txt";

    syncFiles(sourcePath, targetPath);

    printf("Files synchronized successfully!\n");

    return 0;
}