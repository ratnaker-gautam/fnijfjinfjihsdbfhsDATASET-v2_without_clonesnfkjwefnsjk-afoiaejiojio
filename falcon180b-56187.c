//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 100
#define MAX_WORD_LENGTH 20

typedef struct {
    char *english;
    char *alien;
} translation_t;

translation_t translations[MAX_WORDS];
int num_translations = 0;

void add_translation(char *english, char *alien) {
    if (num_translations >= MAX_WORDS) {
        printf("Error: Too many translations.\n");
        exit(1);
    }
    translations[num_translations].english = strdup(english);
    translations[num_translations].alien = strdup(alien);
    num_translations++;
}

char *translate(char *word) {
    int i;
    for (i = 0; i < num_translations; i++) {
        if (strcmp(word, translations[i].english) == 0) {
            return translations[i].alien;
        }
    }
    return word;
}

void translate_sentence(char *sentence) {
    char *token;
    char *new_sentence = malloc(strlen(sentence) + 1);
    strcpy(new_sentence, sentence);
    token = strtok(new_sentence, " ");
    while (token!= NULL) {
        char *translated_token = translate(token);
        printf("%s ", translated_token);
        token = strtok(NULL, " ");
    }
    printf("\n");
    free(new_sentence);
}

int main() {
    add_translation("hello", "qwerty");
    add_translation("world", "asdfgh");
    char *sentence = "hello world";
    translate_sentence(sentence);
    return 0;
}