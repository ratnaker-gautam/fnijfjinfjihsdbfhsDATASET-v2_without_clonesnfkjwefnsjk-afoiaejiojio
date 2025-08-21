//MISTRAL-7B DATASET v1.0 Category: Metadata Extractor ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_LINE_LENGTH 1024
#define KEYWORD_LENGTH 32

typedef struct {
    char name[KEYWORD_LENGTH];
    int offset;
} Metadata;

bool is_keyword(char *str) {
    static const char *keywords[] = {
        "DATA", "BSS", "TEXT", "GLOBAL", "EXTERN", "ALIGN"
    };

    size_t i;
    for (i = 0; i < sizeof(keywords) / sizeof(char *); i++) {
        if (strcasecmp(str, keywords[i]) == 0) {
            return true;
        }
    }

    return false;
}

void extract_metadata(FILE *file, Metadata *metadata, int *num_metadata) {
    char line[MAX_LINE_LENGTH];
    int line_number = 0;

    while (fgets(line, sizeof(line), file)) {
        line_number++;

        if (line[0] == '\'' || line[0] == '/' || line[0] == ';') {
            continue;
        }

        if (sscanf(line, "%s %*s %*d", metadata[*num_metadata].name) != 1) {
            continue;
        }

        if (is_keyword(metadata[*num_metadata].name)) {
            (*num_metadata)++;
        }
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <assembly-file>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (!file) {
        perror("Error opening file");
        return 1;
    }

    Metadata metadata[128];
    int num_metadata = 0;

    extract_metadata(file, metadata, &num_metadata);

    printf("Extracted %d metadata entries:\n", num_metadata);
    for (int i = 0; i < num_metadata; i++) {
        printf("%s: %d\n", metadata[i].name, metadata[i].offset);
    }

    fclose(file);
    return 0;
}