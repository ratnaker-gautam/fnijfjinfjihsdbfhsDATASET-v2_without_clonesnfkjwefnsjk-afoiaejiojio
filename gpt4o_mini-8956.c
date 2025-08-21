//GPT-4o-mini DATASET v1.0 Category: Alien Language Translator ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LEN 256
#define ALIEN_LANGUAGE "ABZQ"

typedef struct {
    char english[20];
    char alien[MAX_LEN];
} DictionaryEntry;

DictionaryEntry dictionary[] = {
    {"hello", "ABZ"},
    {"world", "QZ"},
    {"computer", "BZA"},
    {"language", "ZQAB"},
    {"code", "BAZ"},
    {"alien", "AABB"},
    {"program", "AZBQ"},
    {"translation", "ZBAQ"},
    {"friend", "BAZA"},
    {"data", "QABZA"}
};

int dict_size = sizeof(dictionary) / sizeof(dictionary[0]);

void print_welcome_message() {
    printf("Welcome to the C Alien Language Translator!\n");
    printf("Translate your English words to the alien language!\n\n");
}

void display_dictionary() {
    printf("Available words in the dictionary:\n");
    for (int i = 0; i < dict_size; i++) {
        printf("%s -> %s\n", dictionary[i].english, dictionary[i].alien);
    }
    printf("\n");
}

char* translate_to_alien(const char* word) {
    for (int i = 0; i < dict_size; i++) {
        if (strcmp(word, dictionary[i].english) == 0) {
            return dictionary[i].alien;
        }
    }
    return "UNKNOWN";
}

void translate_sentence(const char* sentence) {
    char* token;
    char* input_copy = strdup(sentence);
    char* rest = input_copy;

    printf("Translating: \"%s\"\n", sentence);
    while ((token = strtok_r(rest, " ", &rest))) {
        char* alien_word = translate_to_alien(token);
        printf("%s ", alien_word);
    }
    printf("\n");

    free(input_copy);
}

int main() {
    char sentence[MAX_LEN];

    print_welcome_message();
    display_dictionary();

    while (1) {
        printf("Enter a sentence to translate (type 'exit' to quit): ");
        fgets(sentence, sizeof(sentence), stdin);
        sentence[strcspn(sentence, "\n")] = 0; // Remove trailing newline

        if (strcmp(sentence, "exit") == 0) {
            break;
        }

        translate_sentence(sentence);
    }

    printf("Thank you for using the C Alien Language Translator. Goodbye!\n");
    return 0;
}