//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Function prototypes
void extract_metadata(char *filename);
void print_metadata(char *filename, int lines, int words, int characters);

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    char *filename = argv[1];
    extract_metadata(filename);
    print_metadata(filename, 0, 0, 0);

    return 0;
}

void extract_metadata(char *filename) {
    FILE *file;
    char ch;
    int lines = 0, words = 0, characters = 0;

    file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error opening file: %s\n", filename);
        exit(1);
    }

    while ((ch = fgetc(file))!= EOF) {
        if (ch == '\n') {
            lines++;
        }
        if (isalpha(ch)) {
            words++;
        }
        characters++;
    }

    fclose(file);
}

void print_metadata(char *filename, int lines, int words, int characters) {
    printf("Filename: %s\n", filename);
    printf("Lines: %d\n", lines);
    printf("Words: %d\n", words);
    printf("Characters: %d\n", characters);
}