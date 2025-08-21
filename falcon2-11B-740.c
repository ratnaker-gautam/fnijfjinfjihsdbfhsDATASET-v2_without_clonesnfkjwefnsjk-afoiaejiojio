//Falcon2-11B DATASET v1.0 Category: Alien Language Translator ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ALIEN_LANGUAGE_SIZE 26

typedef struct {
    char alphabet[ALIEN_LANGUAGE_SIZE];
    int index;
} alien_language_t;

alien_language_t alien_languages[ALIEN_LANGUAGE_SIZE] = {
    {
       .alphabet = "abcdefghijklmnopqrstuvwxyz",
       .index = 0
    },
    {
       .alphabet = "ABCDEFGHIJKLMNOPQRSTUVWXYZ",
       .index = ALIEN_LANGUAGE_SIZE - 1
    },
    {
       .alphabet = "1234567890",
       .index = ALIEN_LANGUAGE_SIZE * 2 - 1
    },
    {
       .alphabet = "!@#$%^&*()",
       .index = ALIEN_LANGUAGE_SIZE * 3 - 1
    },
};

int main(void) {
    char line[1000];

    printf("Enter a line of text to translate: ");
    fgets(line, sizeof(line), stdin);
    line[strcspn(line, "\n")] = 0;

    int length = strlen(line);
    char *p = line;

    for (int i = 0; i < ALIEN_LANGUAGE_SIZE; i++) {
        alien_language_t *language = &alien_languages[i];

        if (length == 0) {
            break;
        }

        if (strlen(language->alphabet) < length) {
            continue;
        }

        if (strncmp(p, language->alphabet, length) == 0) {
            int index = strlen(language->alphabet);

            if (index < length) {
                p += index;
                length -= index;
            } else {
                p += length;
                length = 0;
            }
        } else {
            p += length;
            length = 0;
        }
    }

    if (length > 0) {
        printf("Unknown character: %c\n", line[0]);
    }

    printf("Translation: ");
    for (int i = 0; i < length; i++) {
        char c = p[i];
        int index = c - 'a';

        if (index < 0 || index >= ALIEN_LANGUAGE_SIZE) {
            continue;
        }

        p[i] = alien_languages[index].alphabet[alien_languages[index].index];
        alien_languages[index].index = (alien_languages[index].index + 1) % strlen(alien_languages[index].alphabet);
    }

    printf("%s\n", p);

    return 0;
}