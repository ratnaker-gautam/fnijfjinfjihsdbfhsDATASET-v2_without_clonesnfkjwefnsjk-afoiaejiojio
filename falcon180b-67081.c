//Falcon-180B DATASET v1.0 Category: Cat Language Translator ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_TOKENS 100
#define MAX_WORD_LENGTH 50
#define MAX_SENTENCE_LENGTH 1000
#define MAX_LINE_LENGTH 10000

typedef struct {
    char *word;
    char *translation;
} TranslationPair;

TranslationPair translations[MAX_TOKENS];
int numTranslations = 0;

void addTranslation(char *word, char *translation) {
    if (numTranslations >= MAX_TOKENS) {
        printf("Error: Maximum number of translations reached.\n");
        return;
    }
    translations[numTranslations].word = strdup(word);
    translations[numTranslations].translation = strdup(translation);
    numTranslations++;
}

int loadTranslations(char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error: Could not open translation file.\n");
        return 0;
    }
    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        char *word = strtok(line, " ");
        char *translation = strtok(NULL, " ");
        if (word == NULL || translation == NULL) {
            printf("Error: Invalid translation line.\n");
            continue;
        }
        addTranslation(word, translation);
    }
    fclose(file);
    return 1;
}

char *translateWord(char *word) {
    int i;
    for (i = 0; i < numTranslations; i++) {
        if (strcmp(word, translations[i].word) == 0) {
            return translations[i].translation;
        }
    }
    return NULL;
}

void translateSentence(char *sentence) {
    char *word = strtok(sentence, " ");
    while (word!= NULL) {
        char *translation = translateWord(word);
        if (translation == NULL) {
            printf("%s ", word);
        } else {
            printf("%s ", translation);
        }
        word = strtok(NULL, " ");
    }
    printf("\n");
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s [translation_file]\n", argv[0]);
        return 0;
    }
    loadTranslations(argv[1]);
    char sentence[MAX_SENTENCE_LENGTH];
    printf("Enter a sentence to translate:\n");
    fgets(sentence, MAX_SENTENCE_LENGTH, stdin);
    translateSentence(sentence);
    return 0;
}