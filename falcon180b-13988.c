//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_SIZE 1024
#define MAX_KEYWORDS 10
#define MAX_KEYWORD_LENGTH 20

typedef struct {
    char keyword[MAX_KEYWORD_LENGTH];
    int line_count;
} Keyword;

void initialize_keywords(Keyword* keywords) {
    int i;
    for (i = 0; i < MAX_KEYWORDS; i++) {
        keywords[i].keyword[0] = '\0';
        keywords[i].line_count = 0;
    }
}

int is_keyword(char* keyword, Keyword* keywords) {
    int i;
    for (i = 0; i < MAX_KEYWORDS; i++) {
        if (strcmp(keyword, keywords[i].keyword) == 0) {
            return 1;
        }
    }
    return 0;
}

int count_keywords(char* line, Keyword* keywords) {
    char* token = strtok(line, " \t\n");
    int count = 0;
    while (token!= NULL) {
        if (is_keyword(token, keywords)) {
            count++;
        }
        token = strtok(NULL, " \t\n");
    }
    return count;
}

void print_keywords(Keyword* keywords) {
    int i;
    for (i = 0; i < MAX_KEYWORDS; i++) {
        if (keywords[i].keyword[0]!= '\0') {
            printf("%s: %d\n", keywords[i].keyword, keywords[i].line_count);
        }
    }
}

int main(int argc, char* argv[]) {
    FILE* input_file;
    char line[MAX_LINE_SIZE];
    Keyword keywords[MAX_KEYWORDS];
    initialize_keywords(keywords);
    input_file = fopen(argv[1], "r");
    if (input_file == NULL) {
        printf("Error: Could not open file '%s'\n", argv[1]);
        return 1;
    }
    while (fgets(line, MAX_LINE_SIZE, input_file)!= NULL) {
        int count = count_keywords(line, keywords);
        if (count > 0) {
            printf("Line %d: %d keywords found\n", count, count);
        }
    }
    fclose(input_file);
    print_keywords(keywords);
    return 0;
}