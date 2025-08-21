//MISTRAL-7B DATASET v1.0 Category: Alien Language Translator ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ALIEN_ABC "Xqw%zTg$fRs!dLp@iJk#eH%cKj%lO*mN%q"
#define ALIEN_NUM "0123456789"
#define BUF_SIZE 1024

typedef struct alien_translator {
    char *alien_word;
    char *earth_word;
} translator;

void alien_to_earth(char alien_text[], char earth_text[], int *length) {
    translator dictionary[] = {
        {"klqpxwvgxqjb", "hello"},
        {"jpxlewvgxqjb", "world"},
        {"qjxqxwvgxqjb", "alien"},
        {"jqiwxwvgxqjb", "language"},
        {"pxlewvgxqjb", "translate"}
    };

    char temp_alien[BUF_SIZE];
    char temp_earth[BUF_SIZE];
    int i = 0, j = 0, k = 0, alien_len = 0;

    alien_len = strlen(alien_text);

    for (i = 0; i < alien_len; i++) {
        for (j = 0; j < 5; j++) {
            if (strchr(ALIEN_ABC, alien_text[i]) && strcmp(dictionary[j].alien_word, &alien_text[i])) {
                strncpy(temp_alien, &alien_text[i], strlen(&alien_text[i]) + 1);
                strcpy(temp_earth, dictionary[j].earth_word);
                break;
            }
        }

        if (j != 5) {
            for (k = 0; k < strlen(temp_earth); k++) {
                earth_text[i] = strchr(ALIEN_ABC, temp_earth[k]) ? temp_earth[k] : temp_earth[k];
            }
            break;
        }
    }

    *length = i;
}

int main() {
    char alien_text[BUF_SIZE];
    char earth_text[BUF_SIZE];
    int length;

    printf("Enter alien text: ");
    fgets(alien_text, BUF_SIZE, stdin);

    alien_to_earth(alien_text, earth_text, &length);

    earth_text[length] = '\0';
    printf("Earth text: %s\n", earth_text);

    return 0;
}