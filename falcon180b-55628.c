//Falcon-180B DATASET v1.0 Category: Cat Language Translator ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000
#define WORD_LENGTH_MAX 50

struct word {
    char *english;
    char *cyberpunk;
};

int main(int argc, char *argv[]) {
    if (argc < 2) {
        puts("Usage: cyberpunk <text_file>");
        exit(1);
    }

    FILE *text_file = fopen(argv[1], "r");
    if (text_file == NULL) {
        puts("Error opening file");
        exit(1);
    }

    char line[1024];
    int num_words = 0;

    struct word words[MAX_WORDS];
    int num_translations = 0;

    while (fgets(line, sizeof(line), text_file)!= NULL) {
        char *token = strtok(line, ",.!?;:");
        while (token!= NULL) {
            if (num_words >= MAX_WORDS) {
                puts("Too many words in text");
                exit(1);
            }

            int word_length = strlen(token);
            if (word_length > WORD_LENGTH_MAX) {
                puts("Word is too long");
                exit(1);
            }

            words[num_words].english = strdup(token);
            words[num_words].cyberpunk = malloc(WORD_LENGTH_MAX * sizeof(char));

            int i = 0;
            while (i < word_length) {
                if (isalpha(token[i])) {
                    if (isupper(token[i])) {
                        words[num_words].cyberpunk[i] = token[i] + 32;
                    } else {
                        words[num_words].cyberpunk[i] = token[i] - 32;
                    }
                } else {
                    words[num_words].cyberpunk[i] = token[i];
                }
                i++;
            }
            words[num_words].cyberpunk[i] = '\0';

            num_words++;
            num_translations++;

            token = strtok(NULL, ",.!?;:");
        }
    }

    fclose(text_file);

    for (int i = 0; i < num_words; i++) {
        printf("English: %s\nCyberpunk: %s\n\n", words[i].english, words[i].cyberpunk);
    }

    printf("Total translations: %d\n", num_translations);

    return 0;
}