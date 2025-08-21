//GPT-4o-mini DATASET v1.0 Category: Alien Language Translator ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUFFER_SIZE 1024
#define ALIEN_COUNT 10
#define WORD_MAX 50

typedef struct {
    char english[WORD_MAX];
    char alien[WORD_MAX];
} Translation;

Translation dictionary[ALIEN_COUNT];

void initialize_dictionary() {
    strcpy(dictionary[0].english, "hello");
    strcpy(dictionary[0].alien, "zura");
    
    strcpy(dictionary[1].english, "world");
    strcpy(dictionary[1].alien, "xinta");
    
    strcpy(dictionary[2].english, "friend");
    strcpy(dictionary[2].alien, "ohmara");
    
    strcpy(dictionary[3].english, "enemy");
    strcpy(dictionary[3].alien, "vortok");
    
    strcpy(dictionary[4].english, "goodbye");
    strcpy(dictionary[4].alien, "nikala");
    
    strcpy(dictionary[5].english, "please");
    strcpy(dictionary[5].alien, "krylon");
    
    strcpy(dictionary[6].english, "thank you");
    strcpy(dictionary[6].alien, "shulav");
    
    strcpy(dictionary[7].english, "yes");
    strcpy(dictionary[7].alien, "inara");
    
    strcpy(dictionary[8].english, "no");
    strcpy(dictionary[8].alien, "fron");
    
    strcpy(dictionary[9].english, "help");
    strcpy(dictionary[9].alien, "zelta");
}

int translate_to_alien(const char *word, char *translations) {
    for (int i = 0; i < ALIEN_COUNT; i++) {
        if (strcmp(dictionary[i].english, word) == 0) {
            strcat(translations, dictionary[i].alien);
            strcat(translations, " ");
            return 1;
        }
    }
    return 0;
}

void parse_input_and_translate(const char *input) {
    char word[WORD_MAX];
    char translations[BUFFER_SIZE] = "";

    int index = 0;
    while (sscanf(input + index, "%s", word) == 1) {
        if (!translate_to_alien(word, translations)) {
            strcat(translations, word);
            strcat(translations, " ");
        }
        index += strlen(word) + 1; // Move past the word and space
    }

    printf("Translated Text: %s\n", translations);
}

void display_menu() {
    printf("Welcome to the Alien Language Translator!\n");
    printf("Please enter text in English to translate into Alien language.\n");
    printf("Type 'exit' to quit.\n");
}

int main() {
    char input[BUFFER_SIZE];

    initialize_dictionary();
    display_menu();

    while (1) {
        printf("\nEnter text: ");
        fgets(input, BUFFER_SIZE, stdin);
        
        // Remove trailing newline character from fgets
        size_t len = strlen(input);
        if (len > 0 && input[len - 1] == '\n') {
            input[len - 1] = '\0';
        }

        if (strcmp(input, "exit") == 0) {
            break;
        }

        parse_input_and_translate(input);
    }

    printf("Thank you for using the Alien Language Translator. Goodbye!\n");
    return 0;
}