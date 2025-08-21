//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000 // maximum number of words in the dictionary
#define MAX_WORD_LENGTH 20 // maximum length of a word

struct word {
    char english[MAX_WORD_LENGTH];
    char alien[MAX_WORD_LENGTH];
};

int main() {
    FILE *fp;
    char filename[50] = "dictionary.txt";
    struct word dictionary[MAX_WORDS];
    int num_words = 0;
    char line[100];
    char *token = NULL;

    // load dictionary
    fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("Error: could not open dictionary file.\n");
        exit(1);
    }
    while (fgets(line, sizeof(line), fp)!= NULL) {
        token = strtok(line, " ");
        if (token == NULL)
            continue;
        strcpy(dictionary[num_words].english, token);
        token = strtok(NULL, " ");
        if (token == NULL)
            continue;
        strcpy(dictionary[num_words].alien, token);
        num_words++;
    }
    fclose(fp);

    // prompt user for input
    printf("Enter a sentence to translate:\n");
    char input[1000];
    fgets(input, sizeof(input), stdin);

    // translate input sentence
    char *sentence = strtok(input, " ");
    char translated_sentence[1000] = "";
    while (sentence!= NULL) {
        int i;
        for (i = 0; i < num_words; i++) {
            if (strcmp(sentence, dictionary[i].english) == 0) {
                strcat(translated_sentence, dictionary[i].alien);
                strcat(translated_sentence, " ");
                break;
            }
        }
        if (i == num_words) {
            strcat(translated_sentence, sentence);
            strcat(translated_sentence, " ");
        }
        sentence = strtok(NULL, " ");
    }

    // print translated sentence
    printf("Translated sentence: %s\n", translated_sentence);

    return 0;
}