//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_SIZE 1024
#define MAX_WORD_SIZE 64
#define MAX_KEYWORDS 10

typedef struct {
    char* keyword;
    int count;
} Keyword;

Keyword keywords[MAX_KEYWORDS];
int num_keywords;

void add_keyword(char* keyword) {
    if (num_keywords >= MAX_KEYWORDS) {
        printf("Error: Too many keywords.\n");
        exit(1);
    }
    keywords[num_keywords].keyword = strdup(keyword);
    keywords[num_keywords].count = 0;
    num_keywords++;
}

int is_keyword(char* word) {
    for (int i = 0; i < num_keywords; i++) {
        if (strcmp(word, keywords[i].keyword) == 0) {
            return 1;
        }
    }
    return 0;
}

int main() {
    FILE* resume_file = fopen("resume.txt", "r");
    if (resume_file == NULL) {
        printf("Error: Could not open resume file.\n");
        exit(1);
    }

    char line[MAX_LINE_SIZE];
    while (fgets(line, MAX_LINE_SIZE, resume_file)!= NULL) {
        char* word = strtok(line, " \t\n\r\f\v");
        while (word!= NULL) {
            if (is_keyword(word)) {
                for (int i = 0; i < num_keywords; i++) {
                    if (strcmp(word, keywords[i].keyword) == 0) {
                        keywords[i].count++;
                        break;
                    }
                }
            }
            word = strtok(NULL, " \t\n\r\f\v");
        }
    }

    fclose(resume_file);

    printf("Keyword Counts:\n");
    for (int i = 0; i < num_keywords; i++) {
        printf("%s: %d\n", keywords[i].keyword, keywords[i].count);
    }

    return 0;
}