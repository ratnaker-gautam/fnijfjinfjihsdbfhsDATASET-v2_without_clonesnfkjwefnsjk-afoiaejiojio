//MISTRAL-7B DATASET v1.0 Category: Alien Language Translator ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define WORD_LENGTH 50
#define ALIEN_ALPHABET "XqwE@$%^&*()_+~`|={}[]:;\"'<>,.?/-="

typedef struct {
    char word[WORD_LENGTH];
    int length;
} word_t;

void alien_translate(word_t *word) {
    int i, j;
    char alien_char;

    for (i = 0; i < word->length; i++) {
        j = strchr(ALIEN_ALPHABET, toupper(word->word[i])) - ALIEN_ALPHABET;
        if (j < 0) {
            alien_char = '_';
        } else {
            alien_char = ALIEN_ALPHABET[j];
        }
        putchar(alien_char);
    }

    putchar(' ');
}

int main() {
    word_t words[MAX_WORDS];
    int i, count = 0;
    char line[1024];

    while (fgets(line, sizeof(line), stdin) != NULL) {
        char *token = strtok(line, " ");
        if (token != NULL) {
            strcpy(words[count].word, token);
            words[count].length = strlen(token);
            count++;
        }
    }

    for (i = 0; i < count; i++) {
        alien_translate(&words[i]);
        printf("%s", words[i].word);
        puts(" <-- Alien");
    }

    return 0;
}