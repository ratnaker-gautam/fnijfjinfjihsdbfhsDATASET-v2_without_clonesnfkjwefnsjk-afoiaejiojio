//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define MAX_WORD_LENGTH 64

typedef struct {
    char *filename;
    int line_count;
    int word_count;
} FileMetadata;

void extract_metadata(const char *filename, FileMetadata *metadata) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error opening file: %s\n", filename);
        exit(1);
    }

    char line[MAX_LINE_LENGTH];
    int line_count = 0;
    int word_count = 0;

    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        line_count++;
        char *word = strtok(line, " ");
        while (word!= NULL) {
            word_count++;
            if (strlen(word) > MAX_WORD_LENGTH) {
                printf("Warning: Word '%s' is too long and will be truncated.\n", word);
            }
            word = strtok(NULL, " ");
        }
    }

    metadata->filename = strdup(filename);
    metadata->line_count = line_count;
    metadata->word_count = word_count;

    fclose(file);
}

void print_metadata(const FileMetadata *metadata) {
    printf("File name: %s\n", metadata->filename);
    printf("Line count: %d\n", metadata->line_count);
    printf("Word count: %d\n", metadata->word_count);
}

int main(int argc, char **argv) {
    if (argc < 2) {
        printf("Usage: %s filename\n", argv[0]);
        return 1;
    }

    FileMetadata metadata;
    extract_metadata(argv[1], &metadata);
    print_metadata(&metadata);

    free(metadata.filename);
    return 0;
}