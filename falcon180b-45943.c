//Falcon-180B DATASET v1.0 Category: Text Summarizer ; Style: all-encompassing
#include<stdio.h>
#include<stdlib.h>
#include<string.h>

#define MAX_WORDS 1000
#define MAX_SENTENCE_LENGTH 100

typedef struct {
    char word[MAX_SENTENCE_LENGTH];
    int count;
} WordCount;

int main() {
    FILE *inputFile;
    char sentence[MAX_SENTENCE_LENGTH];
    WordCount words[MAX_WORDS];
    int numWords = 0;
    int i, j;

    inputFile = fopen("input.txt", "r");
    if (inputFile == NULL) {
        printf("Error: could not open input file.\n");
        return 1;
    }

    while (fgets(sentence, MAX_SENTENCE_LENGTH, inputFile)!= NULL) {
        numWords = 0;
        sentence[strcspn(sentence, "\n")] = '\0'; // remove newline character
        char *token = strtok(sentence, ",.?!;:");

        while (token!= NULL) {
            for (i = 0; i < numWords; i++) {
                if (strcmp(token, words[i].word) == 0) {
                    words[i].count++;
                    break;
                }
            }

            if (i == numWords) {
                if (numWords >= MAX_WORDS) {
                    printf("Error: too many unique words (maximum %d).\n", MAX_WORDS);
                    return 1;
                }

                strncpy(words[numWords].word, token, MAX_SENTENCE_LENGTH);
                words[numWords].count = 1;
                numWords++;
            }

            token = strtok(NULL, ",.?!;:");
        }
    }

    fclose(inputFile);

    printf("Word Count:\n");
    for (i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}