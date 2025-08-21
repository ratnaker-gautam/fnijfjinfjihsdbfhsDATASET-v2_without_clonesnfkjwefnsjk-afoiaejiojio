//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define MAX_KEYWORDS 100
#define MAX_KEYWORD_LENGTH 20

typedef struct {
    char *keyword;
    int length;
} Keyword;

int keyword_count = 0;
Keyword keywords[MAX_KEYWORDS];

int compare_keywords(const void *a, const void *b) {
    Keyword *ka = (Keyword *)a;
    Keyword *kb = (Keyword *)b;
    return strcmp(ka->keyword, kb->keyword);
}

void add_keyword(char *keyword) {
    if (keyword_count >= MAX_KEYWORDS) {
        printf("Max number of keywords reached. Ignoring '%s'.\n", keyword);
        return;
    }
    keywords[keyword_count].keyword = strdup(keyword);
    keywords[keyword_count].length = strlen(keyword);
    keyword_count++;
    qsort(keywords, keyword_count, sizeof(Keyword), compare_keywords);
}

int find_keyword(char *keyword) {
    int i;
    for (i = 0; i < keyword_count; i++) {
        if (strcmp(keywords[i].keyword, keyword) == 0) {
            return 1;
        }
    }
    return 0;
}

void print_keywords() {
    int i;
    for (i = 0; i < keyword_count; i++) {
        printf("%s\n", keywords[i].keyword);
    }
}

int is_keyword(char *word) {
    int i;
    for (i = 0; i < keyword_count; i++) {
        if (strncmp(word, keywords[i].keyword, keywords[i].length) == 0) {
            return 1;
        }
    }
    return 0;
}

int main() {
    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, stdin)!= NULL) {
        int i = 0;
        char *word = strtok(line, " ");
        while (word!= NULL) {
            if (is_keyword(word)) {
                printf("%s\n", word);
            }
            word = strtok(NULL, " ");
        }
    }
    return 0;
}