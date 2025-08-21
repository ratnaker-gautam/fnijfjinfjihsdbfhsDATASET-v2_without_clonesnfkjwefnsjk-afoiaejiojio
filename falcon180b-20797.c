//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_SIZE 1024
#define MAX_KEYWORDS 10

typedef struct {
    char keyword[MAX_LINE_SIZE];
    int count;
} Keyword;

typedef struct {
    int num_keywords;
    Keyword keywords[MAX_KEYWORDS];
} Metadata;

void extract_metadata(char* file_path) {
    FILE* file = fopen(file_path, "r");
    if (file == NULL) {
        printf("Error: Unable to open file %s\n", file_path);
        exit(1);
    }

    Metadata metadata;
    metadata.num_keywords = 0;

    // Initialize keywords
    metadata.keywords[0].keyword[0] = '\0';
    metadata.keywords[0].count = 0;

    char line[MAX_LINE_SIZE];
    while (fgets(line, MAX_LINE_SIZE, file)!= NULL) {
        // Remove newline character
        line[strcspn(line, "\n")] = '\0';

        // Count number of keywords
        int i = 0;
        while (i < metadata.num_keywords && strcmp(metadata.keywords[i].keyword, "")!= 0) {
            if (strstr(line, metadata.keywords[i].keyword)!= NULL) {
                metadata.keywords[i].count++;
            }
            i++;
        }

        // Add new keyword if necessary
        if (i == metadata.num_keywords) {
            if (metadata.num_keywords == MAX_KEYWORDS) {
                printf("Error: Maximum number of keywords exceeded\n");
                exit(1);
            }

            strcpy(metadata.keywords[metadata.num_keywords].keyword, line);
            metadata.keywords[metadata.num_keywords].count = 1;
            metadata.num_keywords++;
        }
    }

    fclose(file);

    // Print metadata
    printf("Metadata for file %s:\n", file_path);
    for (int i = 0; i < metadata.num_keywords; i++) {
        printf("%s: %d\n", metadata.keywords[i].keyword, metadata.keywords[i].count);
    }
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        printf("Usage: %s file_path\n", argv[0]);
        exit(1);
    }

    char* file_path = argv[1];
    extract_metadata(file_path);

    return 0;
}