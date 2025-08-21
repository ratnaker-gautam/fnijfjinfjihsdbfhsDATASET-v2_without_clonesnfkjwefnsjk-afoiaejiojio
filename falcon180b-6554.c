//Falcon-180B DATASET v1.0 Category: Cat Language Translator ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    char translation[MAX_WORD_LENGTH];
} word_t;

word_t words[MAX_WORDS];
int num_words = 0;

void load_words() {
    FILE *fp = fopen("words.txt", "r");
    if (fp == NULL) {
        printf("Error loading words\n");
        exit(1);
    }

    char line[MAX_WORD_LENGTH + 1];
    while (fgets(line, MAX_WORD_LENGTH, fp)!= NULL) {
        char *word_start = strtok(line, " ");
        char *word_end = strtok(NULL, " ");

        if (word_start == NULL || word_end == NULL) {
            continue;
        }

        if (num_words >= MAX_WORDS) {
            printf("Error: too many words\n");
            exit(1);
        }

        strcpy(words[num_words].word, word_start);
        strcpy(words[num_words].translation, word_end);
        num_words++;
    }

    fclose(fp);
}

char *translate_word(char *word) {
    int i;
    for (i = 0; i < num_words; i++) {
        if (strcmp(word, words[i].word) == 0) {
            return words[i].translation;
        }
    }

    return word;
}

void translate_text(char *text) {
    char *word_start = strtok(text, " ");
    while (word_start!= NULL) {
        char *word_end = strtok(NULL, " ");
        char *translated_word = translate_word(word_start);

        printf("%s ", translated_word);

        if (word_end == NULL) {
            break;
        }

        word_start = word_end;
    }
}

int main() {
    load_words();

    char text[MAX_WORD_LENGTH * 100];
    printf("Enter text to translate: ");
    fgets(text, MAX_WORD_LENGTH * 100, stdin);

    translate_text(text);

    return 0;
}