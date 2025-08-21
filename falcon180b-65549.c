//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 20

struct word {
    char *english;
    char *alien;
};

int main() {
    FILE *dictionary;
    char line[MAX_WORD_LENGTH];
    struct word words[MAX_WORDS];
    int num_words = 0;
    char input[MAX_WORD_LENGTH];

    // Read in the dictionary file
    dictionary = fopen("dictionary.txt", "r");
    if (dictionary == NULL) {
        printf("Error: could not open dictionary file.\n");
        return 1;
    }

    // Load the dictionary into memory
    while (fgets(line, MAX_WORD_LENGTH, dictionary)!= NULL) {
        words[num_words].english = strdup(line);
        words[num_words].alien = strdup("");
        num_words++;
    }
    fclose(dictionary);

    // Ask user for input
    printf("Enter a sentence to translate into alien language:\n");
    fgets(input, MAX_WORD_LENGTH, stdin);

    // Tokenize the input sentence
    char *token = strtok(input, " ");
    while (token!= NULL) {
        int i;
        for (i = 0; i < num_words; i++) {
            if (strcmp(token, words[i].english) == 0) {
                // Found a match in the dictionary
                strcpy(words[i].alien, "glorp");
                break;
            }
        }
        if (i == num_words) {
            // Word not found in dictionary, leave as is
            strcpy(words[num_words].alien, "");
            num_words++;
        }
        token = strtok(NULL, " ");
    }

    // Print the translated sentence
    printf("Translated sentence:\n");
    for (int i = 0; i < num_words; i++) {
        printf("%s ", words[i].alien);
    }
    printf("\n");

    return 0;
}