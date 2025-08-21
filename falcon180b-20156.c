//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define MAX_TOKENS 100
#define MAX_KEYWORD_LENGTH 20

typedef struct {
    char *name;
    int length;
} Keyword;

int main(int argc, char **argv) {
    FILE *file;
    char line[MAX_LINE_LENGTH];
    char *token;
    char *keywords[MAX_KEYWORD_LENGTH] = {"C", "Java", "Python", "JavaScript", "Ruby"};
    int num_keywords = sizeof(keywords) / sizeof(keywords[0]);
    int num_tokens = 0;
    int i;

    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file %s\n", argv[1]);
        return 1;
    }

    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        num_tokens = 0;
        token = strtok(line, " \t\r\n\f\v");
        while (token!= NULL) {
            for (i = 0; i < num_keywords; i++) {
                if (strcmp(token, keywords[i]) == 0) {
                    printf("Keyword found: %s\n", token);
                    break;
                }
            }
            if (i == num_keywords) {
                printf("Unknown token: %s\n", token);
            }
            num_tokens++;
            token = strtok(NULL, " \t\r\n\f\v");
        }
    }

    fclose(file);
    return 0;
}