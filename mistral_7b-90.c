//MISTRAL-7B DATASET v1.0 Category: Spam Detection System ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define NUM_KEYWORDS 5

// List of keywords to check for
char *keywords[NUM_KEYWORDS] = {
    "viagra",
    "cialis",
    "levitra",
    "male enhancement",
    "get rich quick"
};

void toLowerCase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

int containsKeyword(char *line, int keywordIndex) {
    char lineCopy[MAX_LINE_LENGTH];
    strcpy(lineCopy, line);
    toLowerCase(lineCopy);
    char *token = strtok(lineCopy, " ");
    int found = 0;
    while (token != NULL) {
        toLowerCase(token);
        if (strcmp(token, keywords[keywordIndex]) == 0) {
            found = 1;
            break;
        }
        token = strtok(NULL, " ");
    }
    return found;
}

int main() {
    char line[MAX_LINE_LENGTH];
    int numKeywordsFound = 0;
    while (fgets(line, MAX_LINE_LENGTH, stdin) != NULL) {
        toLowerCase(line);
        for (int i = 0; i < NUM_KEYWORDS; i++) {
            if (containsKeyword(line, i)) {
                numKeywordsFound++;
                break;
            }
        }
    }
    if (numKeywordsFound > 1) {
        printf("SPAM DETECTED\n");
    } else {
        printf("PROBABLY NOT SPAM\n");
    }
    return 0;
}