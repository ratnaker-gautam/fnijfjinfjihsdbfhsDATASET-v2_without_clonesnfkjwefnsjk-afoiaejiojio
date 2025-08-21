//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define MAX_KEYWORDS 10

typedef struct {
    char keyword[MAX_LINE_LENGTH];
    int count;
} Keyword;

void extract_keywords(char *filename) {
    FILE *file;
    char line[MAX_LINE_LENGTH];
    Keyword keywords[MAX_KEYWORDS];
    int num_keywords = 0;

    file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error opening file!\n");
        exit(1);
    }

    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        int i, j, is_keyword = 0;
        char *token;

        // Remove leading/trailing spaces
        for (i = 0, j = strlen(line) - 1; i < j; i++, j--) {
            if (!isspace(line[i]) &&!isspace(line[j])) {
                line[i] = toupper(line[i]);
            } else {
                line[i] = '\0';
            }
        }

        // Check if line contains any keywords
        for (i = 0; i < num_keywords; i++) {
            if (strstr(line, keywords[i].keyword)!= NULL) {
                is_keyword = 1;
                break;
            }
        }

        // Add new keyword if line is not already associated with a keyword
        if (!is_keyword) {
            if (num_keywords >= MAX_KEYWORDS) {
                printf("Maximum number of keywords reached!\n");
                break;
            }
            strcpy(keywords[num_keywords].keyword, line);
            num_keywords++;
        }
    }

    fclose(file);

    // Print keyword counts
    for (int i = 0; i < num_keywords; i++) {
        printf("%s: %d\n", keywords[i].keyword, keywords[i].count);
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    extract_keywords(argv[1]);

    return 0;
}