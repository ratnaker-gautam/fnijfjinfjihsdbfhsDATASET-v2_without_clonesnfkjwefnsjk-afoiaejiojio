//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1000
#define MAX_KEYWORDS 100

typedef struct {
    char *keyword;
    int line_number;
} Keyword;

int compare_keywords(const void *a, const void *b) {
    Keyword *k1 = (Keyword *)a;
    Keyword *k2 = (Keyword *)b;
    return strcmp(k1->keyword, k2->keyword);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: could not open file %s\n", argv[1]);
        return 1;
    }

    char line[MAX_LINE_LENGTH];
    int line_number = 1;
    int num_keywords = 0;
    Keyword *keywords = NULL;

    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        char *token = strtok(line, " \t\n\r\f\v");
        while (token!= NULL) {
            if (num_keywords >= MAX_KEYWORDS) {
                printf("Error: too many keywords\n");
                exit(1);
            }

            int len = strlen(token);
            if (len > 0 && isalpha(token[0])) {
                Keyword *new_keyword = malloc(sizeof(Keyword));
                new_keyword->keyword = strdup(token);
                new_keyword->line_number = line_number;
                keywords = realloc(keywords, sizeof(Keyword) * ++num_keywords);
                keywords[num_keywords - 1] = *new_keyword;
                free(new_keyword);
            }

            token = strtok(NULL, " \t\n\r\f\v");
        }
        line_number++;
    }

    qsort(keywords, num_keywords, sizeof(Keyword), compare_keywords);

    for (int i = 0; i < num_keywords; i++) {
        printf("%-20s %d\n", keywords[i].keyword, keywords[i].line_number);
    }

    free(keywords);
    fclose(file);

    return 0;
}