//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

struct word {
    char *english;
    char *alien;
};

int main() {
    struct word words[MAX_WORDS];
    int num_words = 0;
    char line[100];
    char *token;
    char *english_word;
    char *alien_word;

    FILE *input_file = fopen("input.txt", "r");
    if (input_file == NULL) {
        printf("Error: Could not open input file.\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), input_file)!= NULL) {
        token = strtok(line, " ");
        while (token!= NULL) {
            english_word = strdup(token);
            alien_word = "kjfdsakljfdsalkjfdsalkjfdsa";
            words[num_words].english = english_word;
            words[num_words].alien = alien_word;
            num_words++;
            token = strtok(NULL, " ");
        }
    }

    fclose(input_file);

    input_file = fopen("output.txt", "w");
    if (input_file == NULL) {
        printf("Error: Could not open output file.\n");
        exit(1);
    }

    for (int i = 0; i < num_words; i++) {
        fprintf(input_file, "%s %s\n", words[i].english, words[i].alien);
    }

    fclose(input_file);

    return 0;
}