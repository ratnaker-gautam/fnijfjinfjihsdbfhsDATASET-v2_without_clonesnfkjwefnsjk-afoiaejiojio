//GPT-4o-mini DATASET v1.0 Category: Metadata Extractor ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>

#define MAX_SIZE 256
#define METADATA_SIZE 5

typedef struct {
    char title[MAX_SIZE];
    char author[MAX_SIZE];
    char genre[MAX_SIZE];
    char year[MAX_SIZE];
    char description[MAX_SIZE];
} Metadata;

void extractMetadata(const char *filename, Metadata *meta) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("File open error");
        return;
    }

    char buffer[MAX_SIZE];
    int line_count = 0;

    while (fgets(buffer, sizeof(buffer), file)) {
        switch (line_count) {
            case 0:
                strncpy(meta->title, buffer, MAX_SIZE);
                break;
            case 1:
                strncpy(meta->author, buffer, MAX_SIZE);
                break;
            case 2:
                strncpy(meta->genre, buffer, MAX_SIZE);
                break;
            case 3:
                strncpy(meta->year, buffer, MAX_SIZE);
                break;
            case 4:
                strncpy(meta->description, buffer, MAX_SIZE);
                break;
            default:
                break;
        }
        line_count++;
        if (line_count >= METADATA_SIZE) break;
    }

    fclose(file);
}

void displayMetadata(const Metadata *meta) {
    printf("---------- Metadata ----------\n");
    printf("Title: %s", meta->title);
    printf("Author: %s", meta->author);
    printf("Genre: %s", meta->genre);
    printf("Year: %s", meta->year);
    printf("Description: %s", meta->description);
    printf("------------------------------\n");
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    Metadata meta;
    memset(&meta, 0, sizeof(Metadata)); // Zero out the metadata struct

    extractMetadata(argv[1], &meta);
    
    displayMetadata(&meta);
    
    return EXIT_SUCCESS;
}