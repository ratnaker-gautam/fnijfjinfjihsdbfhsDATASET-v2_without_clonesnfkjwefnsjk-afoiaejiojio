//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000
#define WORD_MAX_LENGTH 50

typedef struct {
    char *english;
    char *alien;
} word_t;

int main() {
    FILE *dict_file;
    word_t words[MAX_WORDS];
    int num_words = 0;

    // Open dictionary file
    dict_file = fopen("dictionary.txt", "r");
    if (dict_file == NULL) {
        printf("Error: could not open dictionary file.\n");
        return 1;
    }

    // Read words from file
    char line[100];
    while (fgets(line, sizeof(line), dict_file)!= NULL) {
        char *word_ptr = strtok(line, " ");
        if (word_ptr == NULL) {
            continue;
        }
        char *english_word = word_ptr;
        char *alien_word = strtok(NULL, " ");
        if (alien_word == NULL) {
            printf("Error: invalid dictionary entry.\n");
            continue;
        }

        // Check if dictionary is full
        if (num_words >= MAX_WORDS) {
            printf("Error: dictionary is full.\n");
            break;
        }

        // Add word to dictionary
        words[num_words].english = strdup(english_word);
        words[num_words].alien = strdup(alien_word);
        num_words++;
    }

    // Close dictionary file
    fclose(dict_file);

    // Translate sentence
    char sentence[1000];
    printf("Enter a sentence to translate: ");
    fgets(sentence, sizeof(sentence), stdin);

    // Tokenize sentence
    char *token = strtok(sentence, " ");
    while (token!= NULL) {
        // Look up word in dictionary
        int i;
        for (i = 0; i < num_words; i++) {
            if (strcmp(token, words[i].english) == 0) {
                // Word found, print alien translation
                printf("%s ", words[i].alien);
                break;
            }
        }
        if (i == num_words) {
            // Word not found, print original word
            printf("%s ", token);
        }
        token = strtok(NULL, " ");
    }
    printf("\n");

    return 0;
}