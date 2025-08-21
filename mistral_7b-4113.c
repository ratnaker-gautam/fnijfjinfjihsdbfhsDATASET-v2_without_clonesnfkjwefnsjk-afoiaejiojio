//MISTRAL-7B DATASET v1.0 Category: Alien Language Translator ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ALIEN_ALPHABET_SIZE 26
#define ENGLISH_ALPHABET_SIZE 26

typedef struct alien_language_t {
    char english;
    char alien;
} alien_language;

alien_language alien_languages[ALIEN_ALPHABET_SIZE];

void load_alien_language() {
    FILE *fp = fopen("alien_language.txt", "r");
    if (fp == NULL) {
        printf("Error: Unable to open alien_language.txt\n");
        exit(EXIT_FAILURE);
    }

    int i = 0;
    char line[100];

    while (fgets(line, sizeof(line), fp)) {
        alien_languages[i].english = line[0];
        alien_languages[i].alien = line[2];
        i++;
    }

    fclose(fp);
}

char translate_english_to_alien(char english) {
    for (int i = 0; i < ALIEN_ALPHABET_SIZE; i++) {
        if (alien_languages[i].english == english) {
            return alien_languages[i].alien;
        }
    }

    return english; // If the character is not found in the alien language, return it as it is
}

char translate_alien_to_english(char alien) {
    for (int i = 0; i < ALIEN_ALPHABET_SIZE; i++) {
        if (alien_languages[i].alien == alien) {
            return alien_languages[i].english;
        }
    }

    return alien; // If the character is not found in the alien language, return it as it is
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        printf("Usage: %s <input.txt> <output.txt>\n", argv[0]);
        return EXIT_FAILURE;
    }

    load_alien_language();

    FILE *input_fp = fopen(argv[1], "r");
    FILE *output_fp = fopen(argv[2], "w");

    if (input_fp == NULL || output_fp == NULL) {
        printf("Error: Unable to open input.txt or output.txt\n");
        exit(EXIT_FAILURE);
    }

    char input_char, output_char;

    while ((input_char = fgetc(input_fp)) != EOF) {
        output_char = translate_english_to_alien(input_char);
        fputc(output_char, output_fp);
    }

    fclose(input_fp);
    fclose(output_fp);

    return EXIT_SUCCESS;
}