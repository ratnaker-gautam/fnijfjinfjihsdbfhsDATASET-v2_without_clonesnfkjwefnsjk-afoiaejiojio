//Falcon-180B DATASET v1.0 Category: Sentiment analysis tool ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <stdbool.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int main() {
    FILE *inputFile;
    char line[1000];
    char word[MAX_WORD_LENGTH];
    char *token;
    int numWords = 0;
    WordCount words[MAX_WORDS];

    inputFile = fopen("romeo_and_juliet.txt", "r");

    if (inputFile == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    while (fgets(line, sizeof(line), inputFile)!= NULL) {
        // Remove newline character
        line[strcspn(line, "\n")] = '\0';

        // Convert all characters to lowercase
        for (int i = 0; i < strlen(line); i++) {
            line[i] = tolower(line[i]);
        }

        // Tokenize line into words
        token = strtok(line, ",.?!;:");
        while (token!= NULL) {
            if (numWords >= MAX_WORDS) {
                printf("Error: Too many words in line.\n");
                return 1;
            }

            // Remove punctuation from end of word
            int len = strlen(token);
            while (len > 0 &&!isalnum(token[len - 1])) {
                len--;
            }
            strncpy(word, token, len);
            word[len] = '\0';

            // Increment count for existing word or add new word
            bool found = false;
            for (int i = 0; i < numWords; i++) {
                if (strcmp(words[i].word, word) == 0) {
                    words[i].count++;
                    found = true;
                    break;
                }
            }
            if (!found) {
                strcpy(words[numWords].word, word);
                words[numWords].count = 1;
                numWords++;
            }

            token = strtok(NULL, ",.?!;:");
        }
    }

    fclose(inputFile);

    // Print word counts
    printf("Word Count:\n");
    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}