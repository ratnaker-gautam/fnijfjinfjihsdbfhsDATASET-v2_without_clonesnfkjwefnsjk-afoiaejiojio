//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

typedef struct {
    char *english;
    char *alien;
} translation_t;

translation_t translations[MAX_WORDS];
int num_translations = 0;

void load_translations() {
    FILE *file = fopen("translations.txt", "r");
    if (file == NULL) {
        printf("Error loading translations file.\n");
        exit(1);
    }

    char line[MAX_WORD_LENGTH];
    while (fgets(line, MAX_WORD_LENGTH, file)!= NULL) {
        char *english_word = strtok(line, ",");
        char *alien_word = strtok(NULL, ",");

        if (english_word == NULL || alien_word == NULL) {
            printf("Invalid translation line: %s\n", line);
            continue;
        }

        translations[num_translations].english = strdup(english_word);
        translations[num_translations].alien = strdup(alien_word);
        num_translations++;
    }

    fclose(file);
}

void translate_text(char *text) {
    char *word = strtok(text, " ");
    while (word!= NULL) {
        int i;
        for (i = 0; i < num_translations; i++) {
            if (strcmp(word, translations[i].english) == 0) {
                printf("%s ", translations[i].alien);
                break;
            }
        }

        if (i == num_translations) {
            printf("%s ", word);
        }

        word = strtok(NULL, " ");
    }

    printf("\n");
}

int main(int argc, char *argv[]) {
    load_translations();

    char input_text[MAX_WORD_LENGTH];
    printf("Enter text to translate:\n");
    fgets(input_text, MAX_WORD_LENGTH, stdin);

    translate_text(input_text);

    return 0;
}