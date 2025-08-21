//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#define MAX_LINE_LENGTH 1000
#define MAX_NUM_KEYWORDS 10

typedef struct {
    char* keyword;
    int line_number;
} Keyword;

int main(int argc, char* argv[]) {
    if (argc < 2) {
        printf("Usage: %s <input_file>\n", argv[0]);
        exit(1);
    }

    FILE* input_file = fopen(argv[1], "r");
    if (input_file == NULL) {
        printf("Error opening file: %s\n", argv[1]);
        exit(1);
    }

    char line[MAX_LINE_LENGTH];
    int line_number = 0;
    int num_keywords = 0;
    Keyword keywords[MAX_NUM_KEYWORDS];

    while (fgets(line, MAX_LINE_LENGTH, input_file)!= NULL) {
        line_number++;
        char* token = strtok(line, " \t\n\r\f");
        while (token!= NULL) {
            if (num_keywords >= MAX_NUM_KEYWORDS) {
                printf("Error: Too many keywords found\n");
                exit(1);
            }
            Keyword* keyword = &keywords[num_keywords];
            keyword->keyword = strdup(token);
            keyword->line_number = line_number;
            num_keywords++;
            token = strtok(NULL, " \t\n\r\f");
        }
    }

    fclose(input_file);

    printf("Keywords found:\n");
    for (int i = 0; i < num_keywords; i++) {
        printf("%s (line %d)\n", keywords[i].keyword, keywords[i].line_number);
    }

    return 0;
}