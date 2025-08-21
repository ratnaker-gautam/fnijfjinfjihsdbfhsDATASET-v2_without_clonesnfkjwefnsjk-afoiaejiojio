//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILE_SIZE 1000000
#define MAX_LINE_SIZE 1000
#define MAX_WORD_SIZE 100
#define MAX_KEYWORDS 10

// Function to check if a string is a valid keyword
int is_keyword(char* str) {
    int i;
    char* keywords[] = {"int", "float", "double", "char", "bool", "void", "if", "else", "while", "for"};
    for (i = 0; i < MAX_KEYWORDS; i++) {
        if (strcmp(str, keywords[i]) == 0) {
            return 1;
        }
    }
    return 0;
}

// Function to extract metadata from a C file
void extract_metadata(char* filename) {
    FILE* fp;
    char line[MAX_LINE_SIZE];
    char* word;
    int num_lines = 0;
    int num_keywords = 0;
    int num_words = 0;

    fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("Error: could not open file %s\n", filename);
        exit(1);
    }

    // Count number of lines in the file
    while (fgets(line, MAX_LINE_SIZE, fp)!= NULL) {
        num_lines++;
    }

    // Count number of keywords in the file
    rewind(fp);
    while (fgets(line, MAX_LINE_SIZE, fp)!= NULL) {
        word = strtok(line, " \t\n\r\f\v");
        while (word!= NULL) {
            if (is_keyword(word)) {
                num_keywords++;
            }
            num_words++;
            word = strtok(NULL, " \t\n\r\f\v");
        }
    }

    // Print metadata
    printf("File: %s\n", filename);
    printf("Number of lines: %d\n", num_lines);
    printf("Number of keywords: %d\n", num_keywords);
    printf("Number of words: %d\n", num_words);

    fclose(fp);
}

int main(int argc, char* argv[]) {
    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    extract_metadata(argv[1]);

    return 0;
}