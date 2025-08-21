//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 100
#define MAX_WORD_LENGTH 20

struct word {
    char *english;
    char *alien;
};

int main() {
    FILE *dict_file;
    char line[MAX_WORD_LENGTH];
    struct word dictionary[MAX_WORDS];
    int num_words = 0;

    // Open the dictionary file
    dict_file = fopen("dictionary.txt", "r");
    if (dict_file == NULL) {
        printf("Error opening dictionary file.\n");
        return 1;
    }

    // Read the dictionary file
    while (fgets(line, MAX_WORD_LENGTH, dict_file)!= NULL) {
        if (num_words >= MAX_WORDS) {
            printf("Dictionary is full.\n");
            break;
        }
        if (line[0] == '#') {
            continue;
        }
        dictionary[num_words].english = strdup(line);
        dictionary[num_words].alien = "";
        num_words++;
    }

    // Prompt the user for a sentence
    printf("Enter a sentence to translate:\n");
    fgets(line, MAX_WORD_LENGTH, stdin);

    // Tokenize the sentence
    char *token = strtok(line, " \t\n\r\f\v");
    while (token!= NULL) {
        // Look up the word in the dictionary
        int i;
        for (i = 0; i < num_words; i++) {
            if (strcmp(token, dictionary[i].english) == 0) {
                printf("%s -> %s\n", token, dictionary[i].alien);
                break;
            }
        }
        // If the word is not found, prompt the user to enter the translation
        if (i == num_words) {
            printf("Translation for '%s' not found in dictionary.\n", token);
            printf("Enter the translation:\n");
            fgets(dictionary[num_words].alien, MAX_WORD_LENGTH, stdin);
            dictionary[num_words].english = strdup(token);
            num_words++;
        }
        token = strtok(NULL, " \t\n\r\f\v");
    }

    // Close the dictionary file
    fclose(dict_file);

    return 0;
}