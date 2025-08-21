//GPT-4o-mini DATASET v1.0 Category: Metadata Extractor ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define MAX_NAME_LENGTH 255
#define MAX_METADATA_LENGTH 512

typedef struct {
    char filename[MAX_NAME_LENGTH];
    char author[MAX_METADATA_LENGTH];
    char date[MAX_METADATA_LENGTH];
    char description[MAX_METADATA_LENGTH];
} FileMetadata;

void printMetadata(FileMetadata *file) {
    printf("Filename: %s\n", file->filename);
    printf("Author: %s\n", file->author);
    printf("Date: %s\n", file->date);
    printf("Description: %s\n\n", file->description);
}

void extractMetadata(const char *filename, FileMetadata *file) {
    // Simulated metadata extraction for demonstration purposes
    strcpy(file->filename, filename);
    snprintf(file->author, MAX_METADATA_LENGTH, "Author of %s", filename);
    snprintf(file->date, MAX_METADATA_LENGTH, "2023-10-01");
    snprintf(file->description, MAX_METADATA_LENGTH, "This is a file named %s.", filename);
}

void readFileList(const char *filenameList, char files[MAX_FILES][MAX_NAME_LENGTH], int *fileCount) {
    FILE *file = fopen(filenameList, "r");
    if (file == NULL) {
        fprintf(stderr, "Could not open file list: %s\n", filenameList);
        exit(EXIT_FAILURE);
    }

    *fileCount = 0;
    while (fgets(files[*fileCount], MAX_NAME_LENGTH, file) && *fileCount < MAX_FILES) {
        // Remove newline character, if present
        files[*fileCount][strcspn(files[*fileCount], "\n")] = 0;
        (*fileCount)++;
    }

    fclose(file);
}

void writeMetadataToFile(FileMetadata *files, int fileCount, const char *outputFile) {
    FILE *file = fopen(outputFile, "w");
    if (file == NULL) {
        fprintf(stderr, "Could not open output file: %s\n", outputFile);
        exit(EXIT_FAILURE);
    }

    for (int i = 0; i < fileCount; i++) {
        fprintf(file, "Filename: %s\n", files[i].filename);
        fprintf(file, "Author: %s\n", files[i].author);
        fprintf(file, "Date: %s\n", files[i].date);
        fprintf(file, "Description: %s\n\n", files[i].description);
    }

    fclose(file);
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <input_file_list> <output_metadata_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    char files[MAX_FILES][MAX_NAME_LENGTH];
    FileMetadata fileMetadata[MAX_FILES];
    int fileCount = 0;

    readFileList(argv[1], files, &fileCount);

    for (int i = 0; i < fileCount; i++) {
        extractMetadata(files[i], &fileMetadata[i]);
    }

    writeMetadataToFile(fileMetadata, fileCount, argv[2]);

    printf("Metadata extraction complete. Output written to %s\n", argv[2]);
    return EXIT_SUCCESS;
}