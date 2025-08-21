//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: complex
#include <stdio.h>
#include <stdlib.h>

#define MAX_LINE_LEN 1024

struct Metadata {
    char *filename;
    int lines;
    int words;
    int chars;
};

void extract_metadata(FILE *fp, struct Metadata *meta) {
    char line[MAX_LINE_LEN];
    int count = 0;

    rewind(fp);

    while (fgets(line, MAX_LINE_LEN, fp)!= NULL) {
        count++;
    }

    meta->lines = count;

    rewind(fp);

    while (fgets(line, MAX_LINE_LEN, fp)!= NULL) {
        char *word = strtok(line, " \t\r\n");
        while (word!= NULL) {
            count++;
            word = strtok(NULL, " \t\r\n");
        }
    }

    meta->words = count;

    rewind(fp);

    while (fgets(line, MAX_LINE_LEN, fp)!= NULL) {
        count += strlen(line);
    }

    meta->chars = count;
}

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error: Could not open file '%s'.\n", argv[1]);
        return 2;
    }

    struct Metadata meta;
    extract_metadata(fp, &meta);

    printf("Filename: %s\n", meta.filename);
    printf("Lines: %d\n", meta.lines);
    printf("Words: %d\n", meta.words);
    printf("Characters: %d\n", meta.chars);

    fclose(fp);

    return 0;
}