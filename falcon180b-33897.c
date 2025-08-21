//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 20

struct word_t {
    char *english;
    char *alien;
};

int main() {
    FILE *dict;
    char line[MAX_WORD_LENGTH];
    char *word;
    struct word_t words[MAX_WORDS];
    int num_words = 0;

    // Open the dictionary file
    dict = fopen("dictionary.txt", "r");
    if (dict == NULL) {
        printf("Error: Could not open dictionary file.\n");
        exit(1);
    }

    // Read in the dictionary
    while (fgets(line, MAX_WORD_LENGTH, dict)!= NULL) {
        word = strtok(line, ",");
        while (word!= NULL) {
            if (num_words >= MAX_WORDS) {
                printf("Error: Dictionary is too large.\n");
                exit(1);
            }
            words[num_words].english = strdup(word);
            words[num_words].alien = NULL;
            num_words++;
            word = strtok(NULL, ",");
        }
    }

    // Close the dictionary file
    fclose(dict);

    // Translate the text
    char text[MAX_WORD_LENGTH];
    printf("Enter text to translate:\n");
    fgets(text, MAX_WORD_LENGTH, stdin);

    // Tokenize the text
    char *token = strtok(text, " ");
    while (token!= NULL) {
        int i;
        for (i = 0; i < num_words; i++) {
            if (strcmp(token, words[i].english) == 0) {
                printf("%s ", words[i].alien);
                break;
            }
        }
        if (i == num_words) {
            printf("Unknown word: %s\n", token);
        }
        token = strtok(NULL, " ");
    }

    return 0;
}