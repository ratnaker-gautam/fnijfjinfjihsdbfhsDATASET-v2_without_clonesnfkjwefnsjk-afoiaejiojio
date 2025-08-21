//GPT-4o-mini DATASET v1.0 Category: Metadata Extractor ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define MAX_FILENAME 256

typedef struct {
    char filename[MAX_FILENAME];
    long size; // in bytes
    char creationDate[20];
    char modificationDate[20];
    char type[50];
} Metadata;

void displayMetadata(Metadata *metadata, int count) {
    printf("\nSurprise! Here are the metadata details:\n");
    for (int i = 0; i < count; i++) {
        printf("File %d:\n", i + 1);
        printf("Filename: %s\n", metadata[i].filename);
        printf("Size: %ld bytes\n", metadata[i].size);
        printf("Creation Date: %s\n", metadata[i].creationDate);
        printf("Modification Date: %s\n", metadata[i].modificationDate);
        printf("Type: %s\n", metadata[i].type);
        printf("---------------\n");
    }
}

const char* getFileExtension(const char *filename) {
    const char *dot = strrchr(filename, '.');
    if (!dot || dot == filename) return "";
    return dot + 1;
}

void extractMetadata(const char *filename, Metadata *metadata) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Error opening file");
        return;
    }
    
    fseek(file, 0, SEEK_END);
    metadata->size = ftell(file);
    fseek(file, 0, SEEK_SET);

    strncpy(metadata->filename, filename, MAX_FILENAME);
    strcpy(metadata->creationDate, "N/A");
    strcpy(metadata->modificationDate, "N/A");
    
    const char *type = getFileExtension(filename);
    strncpy(metadata->type, type, sizeof(metadata->type));
    
    fclose(file);
}

int main() {
    printf("Welcome to the Surprise Metadata Extractor!\n");
    
    Metadata metadata[MAX_FILES];
    int count = 0;

    char input[MAX_FILENAME];
    printf("Please enter file names (up to %d, type 'done' to finish):\n", MAX_FILES);
    
    while (count < MAX_FILES) {
        printf("File #%d: ", count + 1);
        fgets(input, sizeof(input), stdin);
        input[strcspn(input, "\n")] = 0; // Remove newline character
        
        if (strcmp(input, "done") == 0) {
            printf("Surprise! You entered %d files.\n", count);
            break;
        }

        extractMetadata(input, &metadata[count]);
        count++;
    }

    displayMetadata(metadata, count);
    
    printf("Thank you for using the Surprise Metadata Extractor! 🎉\n");
    return 0;
}