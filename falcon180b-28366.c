//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1000

// Function to extract metadata from a C program
void extract_metadata(FILE *fp) {
    char line[MAX_LINE_LENGTH];
    char *author = NULL;
    char *date = NULL;
    int line_number = 0;

    while (fgets(line, MAX_LINE_LENGTH, fp)!= NULL) {
        line_number++;

        // Look for author and date in comments
        if (line[0] == '/' && line[1] == '*') {
            char *comment = line + 2;
            char *author_comment = strstr(comment, "Author:");
            char *date_comment = strstr(comment, "Date:");

            if (author_comment!= NULL) {
                author = strtok(author_comment, " ");
            }

            if (date_comment!= NULL) {
                date = strtok(date_comment, " ");
            }
        }
    }

    if (author!= NULL && date!= NULL) {
        printf("Author: %s\n", author);
        printf("Date: %s\n", date);
    } else {
        printf("No metadata found.\n");
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    FILE *fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error: Could not open file.\n");
        exit(1);
    }

    extract_metadata(fp);

    fclose(fp);
    return 0;
}