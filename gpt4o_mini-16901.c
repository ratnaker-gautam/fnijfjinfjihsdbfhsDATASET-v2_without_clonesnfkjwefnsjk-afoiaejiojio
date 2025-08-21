//GPT-4o-mini DATASET v1.0 Category: Metadata Extractor ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <inttypes.h>

#define MAX_FILES 100
#define FILENAME_LENGTH 256

typedef struct {
    char name[FILENAME_LENGTH];
    uint32_t size;    // File size in bytes
    char type[16];    // File type
    time_t created;   // Creation timestamp
    time_t modified;  // Modification timestamp
} FileMetaData;

void extract_metadata(FileMetaData *file) {
    FILE *fp = fopen(file->name, "rb");
    if (!fp) {
        perror("Failed to open file");
        return;
    }
    
    fseek(fp, 0, SEEK_END);
    file->size = ftell(fp);
    rewind(fp);
    
    // Dummy logic to set file type, assumes .txt and .bin as examples
    if (strstr(file->name, ".txt")) {
        strcpy(file->type, "Text File");
    } else if (strstr(file->name, ".bin")) {
        strcpy(file->type, "Binary File");
    } else {
        strcpy(file->type, "Unknown");
    }

    // Simulate created and modified times
    file->created = time(NULL) - (rand() % 1000000);  // Random created time
    file->modified = time(NULL);                        // Current modified time

    fclose(fp);
}

void display_metadata(const FileMetaData *file) {
    printf("File Name: %s\n", file->name);
    printf("File Size: %" PRIu32 " bytes\n", file->size);
    printf("File Type: %s\n", file->type);
    printf("Created: %s", ctime(&file->created));
    printf("Last Modified: %s\n", ctime(&file->modified));
}

void process_files(int file_count, char files[MAX_FILES][FILENAME_LENGTH]) {
    FileMetaData file_metadata[MAX_FILES];

    for (int i = 0; i < file_count; i++) {
        strncpy(file_metadata[i].name, files[i], FILENAME_LENGTH);
        extract_metadata(&file_metadata[i]);
    }

    for (int i = 0; i < file_count; i++) {
        display_metadata(&file_metadata[i]);
        printf("--------------------------------\n");
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <file1> <file2> ... <fileN>\n", argv[0]);
        return EXIT_FAILURE;
    }

    int file_count = argc - 1;
    char files[MAX_FILES][FILENAME_LENGTH];

    for (int i = 0; i < file_count; i++) {
        strncpy(files[i], argv[i + 1], FILENAME_LENGTH);
    }

    process_files(file_count, files);
    return EXIT_SUCCESS;
}