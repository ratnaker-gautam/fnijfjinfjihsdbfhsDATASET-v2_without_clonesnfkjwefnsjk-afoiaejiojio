//GPT-4o-mini DATASET v1.0 Category: Cat Language Translator ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORD_LEN 50
#define MAX_DICT_SIZE 100

typedef struct {
    char english[MAX_WORD_LEN];
    char cat[MAX_WORD_LEN];
} DictionaryEntry;

typedef DictionaryEntry Dictionary[MAX_DICT_SIZE];

void initDictionary(Dictionary dict) {
    strcpy(dict[0].english, "hello");
    strcpy(dict[0].cat, "mew");
    strcpy(dict[1].english, "goodbye");
    strcpy(dict[1].cat, "purr");
    strcpy(dict[2].english, "friend");
    strcpy(dict[2].cat, "pawtner");
    strcpy(dict[3].english, "food");
    strcpy(dict[3].cat, "noms");
    strcpy(dict[4].english, "play");
    strcpy(dict[4].cat, "chase");
    strcpy(dict[5].english, "sleep");
    strcpy(dict[5].cat, "snooze");
    // Add more words as needed
}

int translateToCat(Dictionary dict, const char* word, char* translation) {
    for (int i = 0; i < MAX_DICT_SIZE; i++) {
        if (strcmp(word, dict[i].english) == 0) {
            strcpy(translation, dict[i].cat);
            return 1;  // Translation found
        }
    }
    return 0;  // Not found
}

void printDictionary(Dictionary dict) {
    printf("English to Cat Dictionary:\n");
    for (int i = 0; i < MAX_DICT_SIZE; i++) {
        if (strlen(dict[i].english) > 0) {
            printf("English: %-10s | Cat: %-10s\n", dict[i].english, dict[i].cat);
        }
    }
}

int main() {
    Dictionary dict = {0};
    initDictionary(dict);

    char input[MAX_WORD_LEN];
    char translation[MAX_WORD_LEN];

    printf("Welcome to the Cat Language Translator!\n");
    printDictionary(dict);
    printf("\nEnter a word in English to translate it to Cat (type 'exit' to quit): \n");

    while (1) {
        printf(">> ");
        fgets(input, sizeof(input), stdin);
        input[strcspn(input, "\n")] = 0; // Remove newline character

        if (strcmp(input, "exit") == 0) {
            printf("Thanks for using the Cat Language Translator! Goodbye!\n");
            break;
        }

        if (translateToCat(dict, input, translation)) {
            printf("%s in Cat is: %s\n\n", input, translation);
        } else {
            printf("Sorry, the word '%s' is not in the dictionary.\n\n", input);
        }
    }

    return 0;
}