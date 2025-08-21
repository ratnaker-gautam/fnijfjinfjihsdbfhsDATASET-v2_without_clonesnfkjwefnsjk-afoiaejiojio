//GEMINI-pro DATASET v1.0 Category: Alien Language Translator ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 256
#define MAX_SENTENCE_LENGTH 1024
#define MAX_DICTIONARY_SIZE 1000

typedef struct {
    char *alien_word;
    char *english_word;
} DictionaryEntry;

DictionaryEntry dictionary[MAX_DICTIONARY_SIZE];
int dictionary_size = 0;

void load_dictionary() {
    FILE *fp = fopen("alien_dictionary.txt", "r");
    if (fp == NULL) {
        perror("Error opening dictionary file");
        exit(1);
    }

    char line[MAX_SENTENCE_LENGTH];
    while (fgets(line, sizeof(line), fp) != NULL) {
        char *alien_word = strtok(line, " ");
        char *english_word = strtok(NULL, "\n");
        if (alien_word != NULL && english_word != NULL) {
            dictionary[dictionary_size].alien_word = strdup(alien_word);
            dictionary[dictionary_size].english_word = strdup(english_word);
            dictionary_size++;
        }
    }

    fclose(fp);
}

char *translate_word(char *alien_word) {
    for (int i = 0; i < dictionary_size; i++) {
        if (strcmp(alien_word, dictionary[i].alien_word) == 0) {
            return dictionary[i].english_word;
        }
    }

    return NULL;
}

void translate_sentence(char *alien_sentence) {
    char *english_sentence = malloc(strlen(alien_sentence) + 1);
    int english_sentence_length = 0;

    char *alien_word = strtok(alien_sentence, " ");
    while (alien_word != NULL) {
        char *english_word = translate_word(alien_word);
        if (english_word != NULL) {
            strcat(english_sentence, english_word);
            english_sentence_length += strlen(english_word);
            strcat(english_sentence, " ");
            english_sentence_length++;
        } else {
            strcat(english_sentence, alien_word);
            english_sentence_length += strlen(alien_word);
            strcat(english_sentence, " ");
            english_sentence_length++;
        }

        alien_word = strtok(NULL, " ");
    }

    english_sentence[english_sentence_length - 1] = '\0';

    printf("%s\n", english_sentence);

    free(english_sentence);
}

int main() {
    load_dictionary();

    char alien_sentence[MAX_SENTENCE_LENGTH];
    printf("Enter an alien sentence: ");
    scanf("%s", alien_sentence);

    translate_sentence(alien_sentence);

    return 0;
}