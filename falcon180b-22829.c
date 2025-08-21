//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 512
#define MAX_KEYWORD_LENGTH 32
#define MAX_KEYWORDS 64

typedef struct {
    char keyword[MAX_KEYWORD_LENGTH];
    int count;
} Keyword;

int main(int argc, char *argv[]) {
    FILE *file;
    char line[MAX_LINE_LENGTH];
    char *token;
    char *filename = argv[1];
    int num_keywords = 0;
    Keyword keywords[MAX_KEYWORDS];

    // Initialize keywords array
    strcpy(keywords[0].keyword, "Cyberpunk");
    keywords[0].count = 0;
    num_keywords = 1;

    // Read file into memory
    file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error: Could not open file '%s'\n", filename);
        exit(1);
    }

    // Count occurrences of each keyword
    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        token = strtok(line, ",.!?;:");
        while (token!= NULL) {
            int i;
            for (i = 0; i < num_keywords; i++) {
                if (strcmp(token, keywords[i].keyword) == 0) {
                    keywords[i].count++;
                    break;
                }
            }
            if (i == num_keywords) {
                // Keyword not found, add it to the array
                if (num_keywords >= MAX_KEYWORDS) {
                    printf("Error: Too many keywords\n");
                    exit(1);
                }
                strcpy(keywords[num_keywords].keyword, token);
                keywords[num_keywords].count = 1;
                num_keywords++;
            }
            token = strtok(NULL, ",.!?;:");
        }
    }

    // Print keyword statistics
    printf("Keyword statistics for file '%s'\n", filename);
    for (int i = 0; i < num_keywords; i++) {
        printf("%s: %d\n", keywords[i].keyword, keywords[i].count);
    }

    return 0;
}