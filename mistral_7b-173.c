//MISTRAL-7B DATASET v1.0 Category: Spam Detection System ; Style: lively
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_KEYWORDS 100
#define KEYWORD_LENGTH 20

struct Keyword {
    char word[KEYWORD_LENGTH];
};

struct Keyword keywords[MAX_KEYWORDS];

bool isSpam(char *message, int numKeywords) {
    for (int i = 0; i < numKeywords; i++) {
        int keywordLength = strlen(keywords[i].word);
        int messageLength = strlen(message);

        for (int j = 0; j <= messageLength - keywordLength; j++) {
            int k;
            bool match = true;

            for (k = 0; k < keywordLength; k++) {
                if (tolower(message[j + k]) != tolower(keywords[i].word[k])) {
                    match = false;
                    break;
                }
            }

            if (match) {
                return true;
            }
        }
    }

    return false;
}

int main() {
    int numKeywords = 0;

    FILE *file = fopen("spam_keywords.txt", "r");

    if (file == NULL) {
        printf("Error opening keywords file.\n");
        return 1;
    }

    char line[100];

    while (fgets(line, sizeof(line), file) != NULL) {
        int keywordLength = strlen(line) - 1;

        if (keywordLength > 0 && keywordLength < KEYWORD_LENGTH) {
            strncpy(keywords[numKeywords].word, line, KEYWORD_LENGTH);
            numKeywords++;
        }
    }

    fclose(file);

    char message[1000] = "Hey there! I've got a great deal for you - buy now and get a 50% discount!";

    bool spam = isSpam(message, numKeywords);

    if (spam) {
        printf("This message is SPAM!\n");
    } else {
        printf("This message is NOT SPAM.\n");
    }

    return 0;
}