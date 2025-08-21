//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <stdbool.h>

#define MAX_LINE_LENGTH 1024
#define MAX_KEYWORDS 10
#define MAX_KEYWORD_LENGTH 20

struct Keyword {
    char keyword[MAX_KEYWORD_LENGTH];
    bool isPresent;
};

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error opening file %s\n", argv[1]);
        return 1;
    }

    char line[MAX_LINE_LENGTH];
    struct Keyword keywords[MAX_KEYWORDS];
    int numKeywords = 0;
    bool isResume = false;

    while (fgets(line, MAX_LINE_LENGTH, fp)!= NULL) {
        line[strcspn(line, "\n")] = '\0'; // remove newline character

        // check for keywords
        for (int i = 0; i < numKeywords; i++) {
            if (strstr(line, keywords[i].keyword)!= NULL) {
                keywords[i].isPresent = true;
            }
        }

        // check if resume
        if (strstr(line, "Objective")!= NULL || strstr(line, "Experience")!= NULL) {
            isResume = true;
        }
    }

    fclose(fp);

    // print results
    if (isResume) {
        printf("This is a resume.\n");
    } else {
        printf("This is not a resume.\n");
    }

    for (int i = 0; i < numKeywords; i++) {
        if (keywords[i].isPresent) {
            printf("%s is present.\n", keywords[i].keyword);
        } else {
            printf("%s is not present.\n", keywords[i].keyword);
        }
    }

    return 0;
}