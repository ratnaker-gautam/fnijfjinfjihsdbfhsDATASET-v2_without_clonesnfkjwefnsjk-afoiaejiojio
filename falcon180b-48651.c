//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_LINE_LENGTH 1024
#define MAX_WORD_LENGTH 64
#define MAX_KEYWORDS 10

typedef struct {
    char *keyword;
    int count;
} Keyword;

Keyword keywords[MAX_KEYWORDS];
int num_keywords = 0;

void add_keyword(char *keyword) {
    if (num_keywords >= MAX_KEYWORDS) {
        printf("Error: Too many keywords\n");
        return;
    }
    keywords[num_keywords].keyword = strdup(keyword);
    keywords[num_keywords].count = 0;
    num_keywords++;
}

bool is_keyword(char *word) {
    for (int i = 0; i < num_keywords; i++) {
        if (strcmp(keywords[i].keyword, word) == 0) {
            keywords[i].count++;
            return true;
        }
    }
    return false;
}

void print_keywords() {
    for (int i = 0; i < num_keywords; i++) {
        printf("%s: %d\n", keywords[i].keyword, keywords[i].count);
    }
}

void parse_line(char *line) {
    char *word = strtok(line, ",.!?;:");
    while (word!= NULL) {
        if (is_keyword(word)) {
            printf("Keyword found: %s\n", word);
        }
        word = strtok(NULL, ",.!?;:");
    }
}

int main() {
    FILE *file;
    char line[MAX_LINE_LENGTH];

    add_keyword("program");
    add_keyword("expect");
    add_keyword("style");
    add_keyword("curious");

    file = fopen("resume.txt", "r");
    if (file == NULL) {
        printf("Error: Could not open file\n");
        return 1;
    }

    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        parse_line(line);
    }

    fclose(file);
    print_keywords();

    return 0;
}