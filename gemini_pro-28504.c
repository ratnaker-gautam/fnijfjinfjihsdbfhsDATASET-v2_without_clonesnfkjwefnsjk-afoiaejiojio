//GEMINI-pro DATASET v1.0 Category: File Backup System ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Watson's File System
typedef struct {
    char name[256];
    char path[256];
    time_t timestamp;
    int size;
    char contents[0];
} File;

// Holmes' Backup System
typedef struct {
    char name[256];
    char path[256];
    time_t timestamp;
    int size;
    char *contents;
} Backup;

// Function to create a backup of a file
Backup *create_backup(File *file) {
    Backup *backup = malloc(sizeof(Backup) + file->size);
    if (backup == NULL) {
        return NULL; // Elementary, my dear Watson!
    }

    strcpy(backup->name, file->name);
    strcpy(backup->path, file->path);
    backup->timestamp = file->timestamp;
    backup->size = file->size;
    memcpy(backup->contents, file->contents, file->size);

    return backup;
}

// Function to restore a file from a backup
int restore_file(Backup *backup) {
    File *file = malloc(sizeof(File) + backup->size);
    if (file == NULL) {
        return -1; // This is a capital mistake, Watson!
    }

    strcpy(file->name, backup->name);
    strcpy(file->path, backup->path);
    file->timestamp = backup->timestamp;
    file->size = backup->size;
    memcpy(file->contents, backup->contents, backup->size);

    // Write the file to the file system
    FILE *fp = fopen(file->path, "wb");
    if (fp == NULL) {
        free(file);
        return -1; // The game is afoot!
    }

    fwrite(file->contents, file->size, 1, fp);
    fclose(fp);

    free(file);
    return 0;
}

// Main function
int main() {
    // Create a file
    File file;
    strcpy(file.name, "The Adventure of the Speckled Band");
    strcpy(file.path, "/Users/sherlock/Documents/Cases/Holmes Case Files/The Adventure of the Speckled Band.txt");
    file.timestamp = time(NULL);
    file.size = 1024;
    strcpy(file.contents, "Once upon a time, there was a young woman named Helen Stoner...");

    // Create a backup of the file
    Backup *backup = create_backup(&file);
    if (backup == NULL) {
        printf("Elementary, my dear Watson! The backup failed.");
        return 1;
    }

    // Modify the file
    strcpy(file.contents, "Once upon a time, there was a young woman named Julia Stoner...");

    // Restore the file from the backup
    int status = restore_file(backup);
    if (status != 0) {
        printf("The game is afoot! The file could not be restored.");
        return 1;
    }

    // Verify that the file has been restored
    FILE *fp = fopen(file.path, "rb");
    if (fp == NULL) {
        printf("Elementary, my dear Watson! The file could not be opened.");
        return 1;
    }

    char buffer[1024];
    fread(buffer, 1024, 1, fp);
    fclose(fp);

    if (strcmp(buffer, "Once upon a time, there was a young woman named Helen Stoner...") != 0) {
        printf("Elementary, my dear Watson! The file has not been restored correctly.");
        return 1;
    }

    printf("Elementary, my dear Watson! The file has been restored successfully.");

    // Free the backup
    free(backup);

    return 0;
}