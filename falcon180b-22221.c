//Falcon-180B DATASET v1.0 Category: Cat Language Translator ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 100
#define MAX_WORD_LENGTH 20

typedef struct {
    char word[MAX_WORD_LENGTH];
    char translation[MAX_WORD_LENGTH];
} WordPair;

int main() {
    WordPair words[MAX_WORDS];
    int numWords = 0;

    // Load word pairs from file
    FILE *file = fopen("words.txt", "r");
    if (file == NULL) {
        printf("Error: Cannot open words.txt\n");
        return 1;
    }

    char line[MAX_WORD_LENGTH * 2 + 2];
    while (fgets(line, sizeof(line), file)!= NULL) {
        char *word = strtok(line, " ");
        char *translation = strtok(NULL, " ");

        if (word == NULL || translation == NULL) {
            printf("Error: Invalid line in words.txt\n");
            fclose(file);
            return 1;
        }

        strcpy(words[numWords].word, word);
        strcpy(words[numWords].translation, translation);
        numWords++;

        if (numWords >= MAX_WORDS) {
            printf("Error: Too many words in words.txt\n");
            fclose(file);
            return 1;
        }
    }

    fclose(file);

    // Translate text
    char inputText[MAX_WORD_LENGTH * 100 + 1];
    printf("Enter text to translate: ");
    fgets(inputText, sizeof(inputText), stdin);

    char outputText[MAX_WORD_LENGTH * 100 + 1];
    outputText[0] = '\0';

    char *token = strtok(inputText, " ");
    while (token!= NULL) {
        int i;
        for (i = 0; i < numWords; i++) {
            if (strcmp(token, words[i].word) == 0) {
                strcat(outputText, words[i].translation);
                strcat(outputText, " ");
                break;
            }
        }

        if (i == numWords) {
            printf("Unknown word: %s\n", token);
        }

        token = strtok(NULL, " ");
    }

    printf("Translated text: %s\n", outputText);

    return 0;
}