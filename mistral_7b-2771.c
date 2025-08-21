//MISTRAL-7B DATASET v1.0 Category: Alien Language Translator ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ALIEN_ABC "XQZWVBMNHTGDFSLKPECIR"
#define ENGLISH_ABC "ABCDEFGHIJKLMNOPQRSTUVWXYZ"

typedef struct AlienWord {
    char *english;
    char *alien;
} AlienWord;

void print_alien_word(const AlienWord *word) {
    int i;
    for (i = 0; ALIEN_ABC[i]; i++) {
        if (strchr(ALIEN_ABC, word->alien[i]))
            putchar(ALIEN_ABC[strchr(ALIEN_ABC, word->alien[i]) - ALIEN_ABC]);
        else
            putchar('?');
    }
    putchar(' ');
}

void print_english_word(const AlienWord *word) {
    printf("%s", word->english);
    putchar(' ');
}

void translate_word(const AlienWord *source) {
    int i;
    char *translated = calloc(strlen(source->english) + 1, sizeof(char));

    for (i = 0; source->english[i]; i++) {
        if (strchr(ENGLISH_ABC, source->english[i]))
            translated[i] = ALIEN_ABC[strchr(ENGLISH_ABC, source->english[i]) - ENGLISH_ABC];
        else
            translated[i] = '?';
    }

    print_alien_word(source);
    print_english_word(source);
    printf("-> ");
    puts(translated);
    free(translated);
}

int main() {
    AlienWord words[] = {
        {"apple", "JLAXF"},
        {"banana", "PQWZV"},
        {"cat", "GTLTG"},
        {"dog", "XCQZF"},
        {"elephant", "ZQMHTG"},
        {"egg", "HTGXQ"},
        {"fish", "SLKDF"},
        {"goat", "DFSLK"},
        {"house", "VBMHTG"},
        {"ice cream", "BMNHTGXQZWV"}
    };

    int i;
    for (i = 0; i < sizeof(words) / sizeof(AlienWord); i++)
        translate_word(&words[i]);

    return 0;
}