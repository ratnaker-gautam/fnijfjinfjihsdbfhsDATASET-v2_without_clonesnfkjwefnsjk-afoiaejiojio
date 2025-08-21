//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_VOCABULARY 100
#define MAX_WORD_LENGTH 20

struct Vocabulary {
    char word[MAX_WORD_LENGTH];
    int translation;
};

int main() {
    FILE *vocabularyFile;
    char line[MAX_WORD_LENGTH];
    struct Vocabulary vocabulary[MAX_VOCABULARY];
    int vocabularySize = 0;

    vocabularyFile = fopen("vocabulary.txt", "r");

    if (vocabularyFile == NULL) {
        printf("Error: Could not open vocabulary file.\n");
        return 1;
    }

    while (fgets(line, MAX_WORD_LENGTH, vocabularyFile)!= NULL) {
        struct Vocabulary *newVocabulary = &vocabulary[vocabularySize];
        strcpy(newVocabulary->word, line);
        vocabularySize++;
    }

    fclose(vocabularyFile);

    char input[MAX_WORD_LENGTH];
    while (1) {
        printf("Enter a word to translate: ");
        fgets(input, MAX_WORD_LENGTH, stdin);
        input[strcspn(input, "\n")] = '\0';

        int translation = -1;
        for (int i = 0; i < vocabularySize; i++) {
            if (strcmp(input, vocabulary[i].word) == 0) {
                translation = vocabulary[i].translation;
                break;
            }
        }

        if (translation == -1) {
            printf("Word not found in vocabulary.\n");
        } else {
            printf("Translation: %d\n", translation);
        }
    }

    return 0;
}