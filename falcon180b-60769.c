//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE 1024
#define MAX_WORD 64

typedef struct {
    char *filename;
    int linenum;
    char *line;
    int numwords;
    char *words[MAX_WORD];
} LineData;

void process_line(LineData *ld) {
    char *word = strtok(ld->line, " \t\n\r\f\v");
    int numwords = 0;

    while (word!= NULL) {
        if (numwords >= MAX_WORD) {
            printf("Error: Too many words on line %d of %s\n", ld->linenum, ld->filename);
            exit(1);
        }

        strcpy(ld->words[numwords], word);
        numwords++;

        word = strtok(NULL, " \t\n\r\f\v");
    }

    ld->numwords = numwords;
}

void print_metadata(const char *filename) {
    FILE *fp;
    char line[MAX_LINE];
    LineData ld;

    fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("Error: Could not open file %s\n", filename);
        exit(1);
    }

    ld.filename = filename;
    ld.linenum = 0;

    while (fgets(line, MAX_LINE, fp)!= NULL) {
        ld.linenum++;
        ld.line = line;
        process_line(&ld);
    }

    fclose(fp);
}

int main(int argc, char **argv) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    print_metadata(argv[1]);

    return 0;
}