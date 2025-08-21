//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILE_NAME_LENGTH 1024
#define MAX_LINE_LENGTH 1024
#define MAX_KEYWORDS 100
#define MAX_KEYWORD_LENGTH 64

typedef struct {
    char *name;
    int line_number;
} Keyword;

typedef struct {
    char *filename;
    FILE *file;
    int num_keywords;
    Keyword *keywords;
} Metadata;

void add_keyword(Metadata *metadata, char *keyword, int line_number) {
    if (metadata->num_keywords >= MAX_KEYWORDS) {
        fprintf(stderr, "Error: Too many keywords.\n");
        exit(1);
    }

    metadata->keywords = realloc(metadata->keywords, sizeof(Keyword) * (metadata->num_keywords + 1));
    metadata->keywords[metadata->num_keywords].name = strdup(keyword);
    metadata->keywords[metadata->num_keywords].line_number = line_number;
    metadata->num_keywords++;
}

void print_metadata(Metadata *metadata) {
    printf("Filename: %s\n", metadata->filename);
    printf("Keywords:\n");
    for (int i = 0; i < metadata->num_keywords; i++) {
        printf("%s (%d)\n", metadata->keywords[i].name, metadata->keywords[i].line_number);
    }
}

int main(int argc, char **argv) {
    if (argc!= 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    char *filename = argv[1];
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        fprintf(stderr, "Error: Could not open file.\n");
        return 1;
    }

    Metadata metadata;
    metadata.filename = filename;
    metadata.file = file;
    metadata.num_keywords = 0;
    metadata.keywords = NULL;

    char line[MAX_LINE_LENGTH];
    char keyword[MAX_KEYWORD_LENGTH];
    int line_number = 1;

    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        line_number++;

        char *token = strtok(line, " \t\r\n");
        while (token!= NULL) {
            if (strlen(token) >= MAX_KEYWORD_LENGTH) {
                fprintf(stderr, "Error: Keyword too long.\n");
                fclose(file);
                return 1;
            }

            strcpy(keyword, token);
            add_keyword(&metadata, keyword, line_number);

            token = strtok(NULL, " \t\r\n");
        }
    }

    fclose(file);

    print_metadata(&metadata);

    return 0;
}