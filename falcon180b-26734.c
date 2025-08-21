//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define MAX_KEYWORDS 20
#define MAX_KEYWORD_LENGTH 20

typedef struct {
    char *keyword;
    int index;
} Keyword;

int main() {
    FILE *fp;
    char line[MAX_LINE_LENGTH];
    char *token;
    char *keywords[MAX_KEYWORDS];
    int num_keywords = 0;
    Keyword *keywords_table[MAX_KEYWORDS];

    printf("Enter keywords to search for (separated by spaces):\n");
    while (fgets(line, MAX_LINE_LENGTH, stdin)!= NULL) {
        token = strtok(line, " ");
        while (token!= NULL) {
            if (num_keywords >= MAX_KEYWORDS) {
                printf("Error: Maximum number of keywords reached.\n");
                exit(1);
            }
            strcpy(keywords[num_keywords], token);
            num_keywords++;
            token = strtok(NULL, " ");
        }
    }
    printf("Enter filename to parse:\n");
    if ((fp = fopen(line, "r")) == NULL) {
        printf("Error: File not found.\n");
        exit(1);
    }
    rewind(fp);
    while (fgets(line, MAX_LINE_LENGTH, fp)!= NULL) {
        token = strtok(line, " ");
        while (token!= NULL) {
            int i;
            for (i = 0; i < num_keywords; i++) {
                if (strcmp(token, keywords[i]) == 0) {
                    if (keywords_table[i] == NULL) {
                        keywords_table[i] = (Keyword *) malloc(sizeof(Keyword));
                        strcpy(keywords_table[i]->keyword, keywords[i]);
                        keywords_table[i]->index = 0;
                    }
                    keywords_table[i]->index++;
                }
            }
            token = strtok(NULL, " ");
        }
    }
    printf("Keywords and their frequency:\n");
    for (int i = 0; i < num_keywords; i++) {
        if (keywords_table[i]!= NULL) {
            printf("%s: %d\n", keywords_table[i]->keyword, keywords_table[i]->index);
        }
    }
    fclose(fp);
    return 0;
}