//GPT-4o-mini DATASET v1.0 Category: Data recovery tool ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define BUFFER_SIZE 1024

// A structure to hold file entries
typedef struct {
    char fileName[50];
    long fileSize;
    char *fileData;
} FileEntry;

void displayWelcomeMessage() {
    printf("🎉 Welcome to Happy Data Recovery Tool! 🎉\n");
    printf("Lost your data? Worry not, we're here to help! 😊\n\n");
}

void initializeFileEntries(FileEntry files[], int count) {
    for (int i = 0; i < count; i++) {
        strcpy(files[i].fileName, "File_");
        char ext[10];
        snprintf(ext, sizeof(ext), "%d.txt", i + 1);
        strcat(files[i].fileName, ext);
        files[i].fileSize = 0;
        files[i].fileData = NULL;
    }
}

void recoverFileData(FileEntry *file) {
    printf("🔍 Recovering file: %s...\n", file->fileName);
    file->fileData = (char *)malloc(BUFFER_SIZE * sizeof(char));
    
    if (!file->fileData) {
        printf("😔 Memory allocation failed for %s\n", file->fileName);
        return;
    }

    snprintf(file->fileData, BUFFER_SIZE, "This is the recovered data of %s. Hooray! 📂", file->fileName);
    file->fileSize = strlen(file->fileData);
    printf("🎉 Successfully recovered %s with size: %ld bytes!\n", file->fileName, file->fileSize);
}

void saveRecoveredFile(const FileEntry *file) {
    if (!file->fileData) {
        printf("No data to save for %s! Please recover the file first! 😟\n", file->fileName);
        return;
    }

    FILE *fp = fopen(file->fileName, "w");
    if (!fp) {
        printf("😨 Unable to open file %s for writing!\n", file->fileName);
        return;
    }

    fwrite(file->fileData, sizeof(char), file->fileSize, fp);
    fclose(fp);
    printf("✅ Successfully saved recovered data to %s! Woohoo! 🎉\n", file->fileName);
}

void cleanup(FileEntry files[], int count) {
    for (int i = 0; i < count; i++) {
        free(files[i].fileData);
    }
}

int main() {
    displayWelcomeMessage();
    
    int fileCount = MAX_FILES;
    FileEntry files[MAX_FILES];

    // Step 1: Initialize file entries
    initializeFileEntries(files, fileCount);

    // Step 2: Recover files
    for (int i = 0; i < fileCount; i++) {
        recoverFileData(&files[i]);
    }

    // Step 3: Save recovered files
    for (int i = 0; i < fileCount; i++) {
        saveRecoveredFile(&files[i]);
    }

    // Cleanup allocated memory
    cleanup(files, fileCount);
    
    printf("\n✨ Data recovery process completed! Enjoy your recovered files! 🎊\n");
    return 0;
}