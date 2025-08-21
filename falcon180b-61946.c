//Falcon-180B DATASET v1.0 Category: Cat Language Translator ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 100
#define MAX_WORD_LENGTH 20

typedef struct {
    char *english;
    char *cat;
} Word;

int main() {
    // Load dictionary
    Word dictionary[] = {
        {"hello", "meow"},
        {"world", "purr"},
        {"how", "mew"},
        {"are", "miao"},
        {"you", "nya"},
        {"doing", "mewo"},
        {"today", "purrpurr"},
        {"fine", "meowmeow"},
        {"thank", "miaomeow"},
        {"goodbye", "purrpurr"}
    };
    int num_words = sizeof(dictionary) / sizeof(dictionary[0]);

    // Get user input
    char input[MAX_WORD_LENGTH + 1];
    printf("Enter a sentence in English:\n");
    fgets(input, MAX_WORD_LENGTH + 1, stdin);
    input[strcspn(input, "\n")] = '\0';

    // Tokenize input
    char *word;
    char *token = strtok(input, " ");
    while (token!= NULL) {
        // Look up word in dictionary
        Word *entry = NULL;
        for (int i = 0; i < num_words; i++) {
            if (strcmp(token, dictionary[i].english) == 0) {
                entry = &dictionary[i];
                break;
            }
        }
        if (entry == NULL) {
            printf("Unknown word: %s\n", token);
        } else {
            printf("%s ", entry->cat);
        }
        // Get next word
        token = strtok(NULL, " ");
    }
    printf("\n");

    return 0;
}