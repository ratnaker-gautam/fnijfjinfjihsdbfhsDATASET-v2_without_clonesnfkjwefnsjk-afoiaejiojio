//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_KEYWORDS 10
#define MAX_KEYWORD_LEN 20

typedef struct {
    char *keyword;
    int len;
} Keyword;

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <resume.txt>\n", argv[0]);
        return 1;
    }

    FILE *fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error: could not open file %s\n", argv[1]);
        return 1;
    }

    char *line = NULL;
    size_t len = 0;
    ssize_t read;

    Keyword keywords[MAX_KEYWORDS] = {{"Education", 9}, {"Experience", 9}, {"Skills", 5}};
    int num_keywords = 0;

    while ((read = getline(&line, &len, fp))!= -1) {
        char *token = strtok(line, " ");
        while (token!= NULL) {
            int i;
            for (i = 0; i < num_keywords; i++) {
                if (strcasecmp(token, keywords[i].keyword) == 0) {
                    printf("%s\n", token);
                }
            }
            token = strtok(NULL, " ");
        }
    }

    free(line);
    fclose(fp);

    return 0;
}