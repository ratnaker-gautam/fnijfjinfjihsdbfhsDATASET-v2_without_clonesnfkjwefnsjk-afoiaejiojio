//GPT-4o-mini DATASET v1.0 Category: Cat Language Translator ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT 1024
#define MAX_WORD 100
#define DICT_SIZE 20

// Define the cat language dictionary
typedef struct {
    char *english;
    char *cat;
} DictEntry;

// Simple cat language dictionary
DictEntry dictionary[DICT_SIZE] = {
    {"hello", "meow"},
    {"food", "nom"},
    {"friend", "purr"},
    {"sleep", "zzz"},
    {"love", "nuu"},
    {"play", "mew"},
    {"water", "splash"},
    {"mouse", "chase"},
    {"toy", "bop"},
    {"good", "paw"},
    {"no", "hiss"},
    {"yes", "chirp"},
    {"human", "whiskers"},
    {"help", "yowl"},
    {"walk", "strut"},
    {"run", "zoom"},
    {"cat", "feline"},
    {"please", "paws"},
    {"thank you", "headbutt"},
    {"sorry", "tail twitch"}
};

// Translate English to Cat language
char* translate_to_cat(const char *word) {
    for (int i = 0; i < DICT_SIZE; i++) {
        if (strcmp(word, dictionary[i].english) == 0) {
            return dictionary[i].cat;
        }
    }
    return word;  // Return the original word if not found
}

// Convert input string to an array of words
int split_words(const char *input, char output[MAX_WORD][MAX_WORD]) {
    int count = 0;
    char *token = strtok((char *)input, " ");
    while (token != NULL && count < MAX_WORD) {
        strcpy(output[count], token);
        count++;
        token = strtok(NULL, " ");
    }
    return count;  // Return the number of words captured
}

// Translate an entire sentence to Cat language
void translate_sentence(const char *input) {
    char words[MAX_WORD][MAX_WORD];
    int word_count = split_words(input, words);
    printf("Cat Translation: ");
    for (int i = 0; i < word_count; i++) {
        printf("%s ", translate_to_cat(words[i]));
    }
    printf("\n");
}

int main() {
    char input[MAX_INPUT];

    printf("Welcome to Cat Language Translator!\n");
    printf("Type a sentence in English (or 'exit' to quit):\n");

    while (1) {
        fgets(input, MAX_INPUT, stdin);
        // Remove the newline character at the end
        input[strcspn(input, "\n")] = 0;

        if (strcmp(input, "exit") == 0) {
            printf("Exiting translator. Meow!\n");
            break;
        }

        translate_sentence(input);
    }

    return 0;
}