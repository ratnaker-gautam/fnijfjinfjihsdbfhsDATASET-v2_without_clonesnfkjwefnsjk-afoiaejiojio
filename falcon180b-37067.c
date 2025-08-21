//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_NUM_KEYWORDS 10

typedef struct {
    char *name;
    int line_num;
} Keyword;

int main(int argc, char *argv[]) {
    FILE *fp;
    char line[MAX_LINE_LENGTH];
    int num_keywords = 0;
    Keyword keywords[MAX_NUM_KEYWORDS];
    char *keyword = NULL;

    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error opening file %s\n", argv[1]);
        return 1;
    }

    while (fgets(line, MAX_LINE_LENGTH, fp)!= NULL) {
        // Check for keywords in line
        while ((keyword = strtok(line, " \t\n\r\f\v"))!= NULL) {
            for (int i = 0; i < num_keywords; i++) {
                if (strcmp(keyword, keywords[i].name) == 0) {
                    keywords[i].line_num++;
                    break;
                }
            }

            if (num_keywords >= MAX_NUM_KEYWORDS) {
                printf("Maximum number of keywords reached\n");
                break;
            }

            keyword = strtok(NULL, " \t\n\r\f\v");
            if (keyword == NULL) {
                break;
            }

            keywords[num_keywords].name = strdup(keyword);
            keywords[num_keywords].line_num = 1;
            num_keywords++;
        }
    }

    fclose(fp);

    // Print keyword statistics
    printf("Keyword Statistics:\n");
    for (int i = 0; i < num_keywords; i++) {
        printf("%s: %d\n", keywords[i].name, keywords[i].line_num);
    }

    return 0;
}