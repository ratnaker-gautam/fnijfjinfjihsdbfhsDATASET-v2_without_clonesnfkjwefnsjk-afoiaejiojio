//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_KEYWORD_LENGTH 64
#define MAX_KEYWORDS 100

struct keyword {
    char keyword[MAX_KEYWORD_LENGTH];
    int frequency;
};

struct keyword keywords[MAX_KEYWORDS];
int num_keywords = 0;

void add_keyword(char *keyword) {
    int i;
    for (i = 0; i < num_keywords; i++) {
        if (strcmp(keywords[i].keyword, keyword) == 0) {
            keywords[i].frequency++;
            return;
        }
    }
    if (num_keywords == MAX_KEYWORDS) {
        printf("Error: Maximum number of keywords reached\n");
        exit(1);
    }
    strcpy(keywords[num_keywords].keyword, keyword);
    keywords[num_keywords].frequency = 1;
    num_keywords++;
}

void print_keywords() {
    int i;
    for (i = 0; i < num_keywords; i++) {
        printf("%s: %d\n", keywords[i].keyword, keywords[i].frequency);
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }
    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: Could not open file\n");
        return 1;
    }
    char line[1024];
    char *word;
    int line_number = 1;
    while (fgets(line, sizeof(line), file)!= NULL) {
        char *keywords_in_line = strtok(line, ",.?!;:");
        while (keywords_in_line!= NULL) {
            word = strtok(keywords_in_line, ",.?!;:");
            while (word!= NULL) {
                if (isalpha(word[0])) {
                    add_keyword(word);
                }
                word = strtok(NULL, ",.?!;:");
            }
            keywords_in_line = strtok(NULL, ",.?!;:");
        }
        line_number++;
    }
    fclose(file);
    print_keywords();
    return 0;
}