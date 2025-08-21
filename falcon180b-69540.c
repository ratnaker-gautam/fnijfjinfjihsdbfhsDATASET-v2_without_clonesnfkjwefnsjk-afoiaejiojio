//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 100

struct word {
    char *english;
    char *alien;
};

bool load_words(struct word words[], int *num_words) {
    FILE *file = fopen("words.txt", "r");
    if (file == NULL) {
        return false;
    }

    char line[MAX_WORD_LENGTH];
    int i = 0;

    while (fgets(line, MAX_WORD_LENGTH, file)!= NULL) {
        char *token = strtok(line, ",");
        if (token == NULL) {
            continue;
        }

        struct word word = {strdup(token), strdup("")};
        words[i++] = word;

        if (i >= MAX_WORDS) {
            break;
        }
    }

    fclose(file);

    *num_words = i;
    return true;
}

void save_words(struct word words[], int num_words) {
    FILE *file = fopen("words.txt", "w");
    if (file == NULL) {
        return;
    }

    for (int i = 0; i < num_words; i++) {
        fprintf(file, "%s,%s\n", words[i].english, words[i].alien);
    }

    fclose(file);
}

void translate_sentence(char *sentence, struct word words[], int num_words) {
    char *token = strtok(sentence, " ");
    while (token!= NULL) {
        for (int i = 0; i < num_words; i++) {
            if (strcmp(token, words[i].english) == 0) {
                printf("%s ", words[i].alien);
                break;
            }
        }

        token = strtok(NULL, " ");
    }

    printf("\n");
}

int main() {
    struct word words[MAX_WORDS];
    int num_words = 0;

    if (!load_words(words, &num_words)) {
        return 1;
    }

    char sentence[MAX_WORD_LENGTH];
    printf("Enter a sentence to translate:\n");
    fgets(sentence, MAX_WORD_LENGTH, stdin);

    translate_sentence(sentence, words, num_words);

    save_words(words, num_words);

    return 0;
}