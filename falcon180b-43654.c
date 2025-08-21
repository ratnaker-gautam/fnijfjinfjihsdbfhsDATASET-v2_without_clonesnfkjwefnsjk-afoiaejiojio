//Falcon-180B DATASET v1.0 Category: Cat Language Translator ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <stdbool.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 100

typedef struct {
    char english[MAX_WORD_LENGTH];
    char cat[MAX_WORD_LENGTH];
} Word;

Word words[MAX_WORDS];
int num_words = 0;

void load_words() {
    FILE *file = fopen("words.txt", "r");
    if (file == NULL) {
        printf("Error loading words.txt\n");
        exit(1);
    }

    char line[MAX_WORD_LENGTH];
    while (fgets(line, MAX_WORD_LENGTH, file)!= NULL) {
        char *english = strtok(line, " ");
        char *cat = strtok(NULL, " ");

        if (english == NULL || cat == NULL) {
            printf("Invalid line in words.txt: %s\n", line);
            continue;
        }

        strcpy(words[num_words].english, english);
        strcpy(words[num_words].cat, cat);
        num_words++;
    }

    fclose(file);
}

void translate_sentence(char sentence[]) {
    char *token = strtok(sentence, " ");
    while (token!= NULL) {
        bool found_word = false;
        for (int i = 0; i < num_words; i++) {
            if (strcmp(token, words[i].english) == 0) {
                printf("%s ", words[i].cat);
                found_word = true;
                break;
            }
        }

        if (!found_word) {
            printf("%s ", token);
        }

        token = strtok(NULL, " ");
    }

    printf("\n");
}

int main() {
    load_words();

    char sentence[MAX_WORD_LENGTH];
    printf("Enter a sentence to translate:\n");
    fgets(sentence, MAX_WORD_LENGTH, stdin);

    translate_sentence(sentence);

    return 0;
}