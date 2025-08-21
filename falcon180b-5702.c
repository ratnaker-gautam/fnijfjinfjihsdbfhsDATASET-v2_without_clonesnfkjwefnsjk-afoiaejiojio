//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_SIZE 1000

// Function prototypes
void extract_metadata(FILE *fp, int depth);
void print_metadata(int depth, char *filename, char *author, char *title, char *date);

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    FILE *fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error: Could not open file '%s'\n", argv[1]);
        exit(1);
    }

    char line[MAX_LINE_SIZE];
    while (fgets(line, MAX_LINE_SIZE, fp)!= NULL) {
        if (strstr(line, "<metadata>")!= NULL) {
            extract_metadata(fp, 0);
        }
    }

    fclose(fp);
    return 0;
}

void extract_metadata(FILE *fp, int depth) {
    char line[MAX_LINE_SIZE];
    while (fgets(line, MAX_LINE_SIZE, fp)!= NULL) {
        if (strstr(line, "</metadata>")!= NULL) {
            return;
        }

        char *filename = NULL;
        char *author = NULL;
        char *title = NULL;
        char *date = NULL;

        if (sscanf(line, "<filename>%[^\n]</filename>", filename) == 1) {
            // Do something with filename
        }
        else if (sscanf(line, "<author>%[^\n]</author>", author) == 1) {
            // Do something with author
        }
        else if (sscanf(line, "<title>%[^\n]</title>", title) == 1) {
            // Do something with title
        }
        else if (sscanf(line, "<date>%[^\n]</date>", date) == 1) {
            // Do something with date
        }
        else if (strstr(line, "<metadata>")!= NULL) {
            depth++;
            extract_metadata(fp, depth);
            depth--;
        }
    }
}

void print_metadata(int depth, char *filename, char *author, char *title, char *date) {
    for (int i = 0; i < depth; i++) {
        printf("  ");
    }
    printf("Filename: %s\n", filename);
    printf("Author: %s\n", author);
    printf("Title: %s\n", title);
    printf("Date: %s\n", date);
}