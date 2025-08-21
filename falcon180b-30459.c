//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_VOCABULARY_SIZE 1000
#define MAX_WORD_LENGTH 10
#define UNKNOWN_WORD "unknown"

typedef struct {
    char english[MAX_WORD_LENGTH];
    char alien[MAX_WORD_LENGTH];
} Vocabulary;

Vocabulary vocabulary[MAX_VOCABULARY_SIZE];
int vocabulary_size = 0;

void load_vocabulary(FILE *file) {
    char line[MAX_WORD_LENGTH];
    while (fgets(line, MAX_WORD_LENGTH, file)!= NULL) {
        char *english_word = strtok(line, " ");
        char *alien_word = strtok(NULL, " ");
        if (english_word!= NULL && alien_word!= NULL) {
            strcpy(vocabulary[vocabulary_size].english, english_word);
            strcpy(vocabulary[vocabulary_size].alien, alien_word);
            vocabulary_size++;
        }
    }
}

void save_vocabulary(FILE *file) {
    for (int i = 0; i < vocabulary_size; i++) {
        fprintf(file, "%s %s\n", vocabulary[i].english, vocabulary[i].alien);
    }
}

char *translate_word(char *word) {
    for (int i = 0; i < vocabulary_size; i++) {
        if (strcmp(word, vocabulary[i].english) == 0) {
            return vocabulary[i].alien;
        }
    }
    return UNKNOWN_WORD;
}

int main() {
    FILE *vocabulary_file = fopen("vocabulary.txt", "r");
    if (vocabulary_file == NULL) {
        printf("Error: could not open vocabulary file.\n");
        return 1;
    }
    load_vocabulary(vocabulary_file);
    fclose(vocabulary_file);

    char sentence[MAX_WORD_LENGTH];
    printf("Enter a sentence to translate:\n");
    fgets(sentence, MAX_WORD_LENGTH, stdin);

    char *token = strtok(sentence, " ");
    while (token!= NULL) {
        char *translation = translate_word(token);
        if (strcmp(translation, UNKNOWN_WORD) == 0) {
            printf("%s ", token);
        } else {
            printf("%s ", translation);
        }
        token = strtok(NULL, " ");
    }
    printf("\n");

    FILE *output_file = fopen("output.txt", "w");
    if (output_file == NULL) {
        printf("Error: could not open output file.\n");
        return 1;
    }
    save_vocabulary(output_file);
    fclose(output_file);

    return 0;
}