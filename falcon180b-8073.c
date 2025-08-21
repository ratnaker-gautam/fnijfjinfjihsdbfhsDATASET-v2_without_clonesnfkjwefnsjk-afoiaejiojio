//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_KEYWORDS 10
#define MAX_KEYWORD_LENGTH 32

typedef struct {
    char *name;
    int line_number;
} Keyword;

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file: %s\n", argv[1]);
        return 2;
    }

    char line[MAX_LINE_LENGTH];
    char *keywords[MAX_KEYWORDS] = {NULL};
    int num_keywords = 0;

    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        char *token = strtok(line, ",.;:?!-");
        while (token!= NULL) {
            int i;
            for (i = 0; i < num_keywords; i++) {
                if (strcmp(token, keywords[i]) == 0) {
                    break;
                }
            }
            if (i == num_keywords) {
                if (num_keywords == MAX_KEYWORDS) {
                    printf("Error: too many keywords\n");
                    fclose(file);
                    return 3;
                }
                keywords[num_keywords++] = strdup(token);
            }
            token = strtok(NULL, ",.;:?!-");
        }
    }

    fclose(file);

    printf("Keywords:\n");
    for (int i = 0; i < num_keywords; i++) {
        printf("%s\n", keywords[i]);
    }

    return 0;
}