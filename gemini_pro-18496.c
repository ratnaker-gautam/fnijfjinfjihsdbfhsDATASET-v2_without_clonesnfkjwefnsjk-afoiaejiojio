//GEMINI-pro DATASET v1.0 Category: Alien Language Translator ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char *alien;
    char *english;
} translation;

translation dictionary[] = {
    {"plover", "apple"},
    {"krange", "banana"},
    {"flim", "cherry"},
    {"glop", "grape"},
    {"moop", "orange"},
    {"zarg", "pineapple"},
    {"wibble", "strawberry"},
};

int num_translations = sizeof(dictionary) / sizeof(dictionary[0]);

char *translate(char *alien) {
    for (int i = 0; i < num_translations; i++) {
        if (strcmp(alien, dictionary[i].alien) == 0) {
            return dictionary[i].english;
        }
    }
    return NULL;
}

int main() {
    char alien_sentence[] = "plover krange flim";
    char *english_sentence = malloc(strlen(alien_sentence) * 10);

    char *word = strtok(alien_sentence, " ");
    while (word != NULL) {
        char *translation = translate(word);
        if (translation == NULL) {
            printf("Unknown word: %s\n", word);
        } else {
            strcat(english_sentence, translation);
            strcat(english_sentence, " ");
        }
        word = strtok(NULL, " ");
    }

    printf("English sentence: %s\n", english_sentence);
    free(english_sentence);
    return 0;
}