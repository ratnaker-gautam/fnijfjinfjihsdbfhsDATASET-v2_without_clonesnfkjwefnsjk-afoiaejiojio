//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define MAX_KEYWORDS 100

typedef struct {
    char *keyword;
    int line_number;
} keyword_t;

void print_keyword_list(keyword_t *keywords, int num_keywords) {
    printf("Keyword list:\n");
    for (int i = 0; i < num_keywords; i++) {
        printf("%s (line %d)\n", keywords[i].keyword, keywords[i].line_number);
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: could not open file '%s'\n", argv[1]);
        return 1;
    }

    char *line = NULL;
    size_t line_capacity = 0;
    int num_keywords = 0;
    keyword_t *keywords = NULL;

    while (getline(&line, &line_capacity, file)!= -1) {
        int line_number = 1;
        char *keyword = strtok(line, " \t\n\r\f\v");
        while (keyword!= NULL) {
            if (num_keywords >= MAX_KEYWORDS) {
                printf("Error: too many keywords (max %d)\n", MAX_KEYWORDS);
                return 1;
            }
            keywords = realloc(keywords, sizeof(keyword_t) * (num_keywords + 1));
            if (keywords == NULL) {
                printf("Error: could not allocate memory\n");
                return 1;
            }
            keywords[num_keywords].keyword = strdup(keyword);
            keywords[num_keywords].line_number = line_number;
            num_keywords++;
            keyword = strtok(NULL, " \t\n\r\f\v");
        }
        line_number++;
    }

    fclose(file);

    if (num_keywords == 0) {
        printf("No keywords found in file '%s'\n", argv[1]);
        return 0;
    }

    print_keyword_list(keywords, num_keywords);

    return 0;
}