//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LEN 20

typedef struct {
    char *english;
    char *alien;
} TranslationPair;

TranslationPair translations[MAX_WORDS];
int numTranslations = 0;

void addTranslation(char *english, char *alien) {
    if (numTranslations >= MAX_WORDS) {
        printf("Error: Too many translations!\n");
        exit(1);
    }
    translations[numTranslations].english = strdup(english);
    translations[numTranslations].alien = strdup(alien);
    numTranslations++;
}

void translate(char *sentence) {
    char *token = strtok(sentence, " ");
    while (token!= NULL) {
        bool foundTranslation = false;
        for (int i = 0; i < numTranslations; i++) {
            if (strcmp(token, translations[i].english) == 0) {
                printf("%s ", translations[i].alien);
                foundTranslation = true;
                break;
            }
        }
        if (!foundTranslation) {
            printf("%s ", token);
        }
        token = strtok(NULL, " ");
    }
    printf("\n");
}

int main() {
    addTranslation("hello", "zog");
    addTranslation("world", "florp");
    addTranslation("how", "glib");
    addTranslation("are", "snurp");
    addTranslation("you", "blibber");

    char input[MAX_WORD_LEN];
    printf("Enter a sentence to translate:\n");
    fgets(input, MAX_WORD_LEN, stdin);
    translate(input);

    return 0;
}