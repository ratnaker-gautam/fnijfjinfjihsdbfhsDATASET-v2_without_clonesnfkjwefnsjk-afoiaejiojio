//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define MAX_KEYWORDS 10

typedef struct keyword {
    char *name;
    int count;
} Keyword;

int main(int argc, char *argv[]) {
    FILE *fp;
    char line[MAX_LINE_LENGTH];
    char *keyword[MAX_KEYWORDS];
    int num_keywords = 0;
    Keyword k[MAX_KEYWORDS];
    int i;

    if (argc < 2) {
        printf("Usage: %s filename\n", argv[0]);
        exit(1);
    }

    fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error: could not open file %s\n", argv[1]);
        exit(1);
    }

    while (fgets(line, MAX_LINE_LENGTH, fp)!= NULL) {
        int len = strlen(line);
        if (len >= 2 && line[0] == '/' && line[1] == '*') {
            // comment
            continue;
        }
        for (i = 0; i < num_keywords; i++) {
            if (strstr(line, keyword[i])!= NULL) {
                k[i].count++;
                break;
            }
        }
        if (i == num_keywords) {
            for (i = 0; i < num_keywords; i++) {
                if (k[i].count == 0) {
                    strcpy(keyword[i], line);
                    k[i].count = 1;
                    num_keywords++;
                    break;
                }
            }
        }
    }

    for (i = 0; i < num_keywords; i++) {
        printf("%s: %d\n", k[i].name, k[i].count);
    }

    fclose(fp);
    return 0;
}