//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024

struct metadata {
    char *filename;
    int line_count;
    int word_count;
    int char_count;
};

void process_line(char *line, struct metadata *metadata) {
    int i, j, word_count = 0;
    char *word;

    for (i = 0; line[i]!= '\0'; i++) {
        if (isspace(line[i])) {
            word_count++;
        }
    }

    metadata->word_count += word_count;
    metadata->char_count += strlen(line);
}

int main(int argc, char **argv) {
    FILE *fp;
    char line[MAX_LINE_LENGTH];
    struct metadata metadata;

    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    metadata.filename = argv[1];
    metadata.line_count = 0;
    metadata.word_count = 0;
    metadata.char_count = 0;

    fp = fopen(metadata.filename, "r");
    if (fp == NULL) {
        printf("Error opening file '%s'\n", metadata.filename);
        return 1;
    }

    while (fgets(line, MAX_LINE_LENGTH, fp)!= NULL) {
        process_line(line, &metadata);
        metadata.line_count++;
    }

    fclose(fp);

    printf("Filename: %s\n", metadata.filename);
    printf("Line count: %d\n", metadata.line_count);
    printf("Word count: %d\n", metadata.word_count);
    printf("Character count: %d\n", metadata.char_count);

    return 0;
}