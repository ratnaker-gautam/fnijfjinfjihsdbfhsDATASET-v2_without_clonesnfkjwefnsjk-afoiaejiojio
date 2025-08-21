//Falcon-180B DATASET v1.0 Category: Cat Language Translator ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

typedef struct {
    char *english;
    char *cat;
} Word;

int main() {
    FILE *dictionary;
    char line[MAX_WORD_LENGTH];
    char *token;
    Word words[MAX_WORDS];
    int num_words = 0;

    // Open the dictionary file
    dictionary = fopen("dictionary.txt", "r");
    if (dictionary == NULL) {
        printf("Error: Could not open dictionary file.\n");
        return 1;
    }

    // Read the dictionary file and store the words in an array
    while (fgets(line, MAX_WORD_LENGTH, dictionary)!= NULL) {
        token = strtok(line, " ");
        while (token!= NULL) {
            if (num_words >= MAX_WORDS) {
                printf("Error: Dictionary is too large.\n");
                fclose(dictionary);
                return 1;
            }
            words[num_words].english = strdup(token);
            words[num_words].cat = "";
            num_words++;
            token = strtok(NULL, " ");
        }
    }
    fclose(dictionary);

    // Translate the input text
    char input_text[MAX_WORD_LENGTH];
    printf("Enter the text to translate: ");
    fgets(input_text, MAX_WORD_LENGTH, stdin);

    // Tokenize the input text
    char *input_token = strtok(input_text, " ");
    while (input_token!= NULL) {
        // Look up the word in the dictionary
        int i;
        for (i = 0; i < num_words; i++) {
            if (strcmp(input_token, words[i].english) == 0) {
                // Word found in dictionary
                printf("%s -> %s\n", input_token, words[i].cat);
                break;
            }
        }
        if (i == num_words) {
            // Word not found in dictionary
            printf("%s ->???\n", input_token);
        }
        input_token = strtok(NULL, " ");
    }

    return 0;
}