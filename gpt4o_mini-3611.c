//GPT-4o-mini DATASET v1.0 Category: Alien Language Translator ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 100
#define ALIEN_VOCAB_SIZE 10

typedef struct {
    char english[MAX_LENGTH];
    char alien[MAX_LENGTH];
} Translation;

Translation dictionary[ALIEN_VOCAB_SIZE];

void initialize_dictionary() {
    strcpy(dictionary[0].english, "hello");
    strcpy(dictionary[0].alien, "zorlak");
    
    strcpy(dictionary[1].english, "world");
    strcpy(dictionary[1].alien, "greeting");
    
    strcpy(dictionary[2].english, "friend");
    strcpy(dictionary[2].alien, "plok");
    
    strcpy(dictionary[3].english, "computer");
    strcpy(dictionary[3].alien, "quasar");
    
    strcpy(dictionary[4].english, "language");
    strcpy(dictionary[4].alien, "-blor");
    
    strcpy(dictionary[5].english, "love");
    strcpy(dictionary[5].alien, "na'kri");
    
    strcpy(dictionary[6].english, "space");
    strcpy(dictionary[6].alien, "gralox");
    
    strcpy(dictionary[7].english, "time");
    strcpy(dictionary[7].alien, "ziptar");
    
    strcpy(dictionary[8].english, "code");
    strcpy(dictionary[8].alien, "kurfl");
    
    strcpy(dictionary[9].english, "learn");
    strcpy(dictionary[9].alien, "vaxin");
}

void translate_to_alien(const char *input, char *output) {
    char *token = strtok(input, " ");
    output[0] = '\0'; // Initialize output string to empty

    while (token != NULL) {
        int found = 0;
        for (int i = 0; i < ALIEN_VOCAB_SIZE; i++) {
            if (strcmp(token, dictionary[i].english) == 0) {
                strcat(output, dictionary[i].alien);
                strcat(output, " "); // Add a space between words
                found = 1;
                break;
            }
        }
        if (!found) {
            strcat(output, token); // Keep original word if no translation
            strcat(output, " ");
        }
        token = strtok(NULL, " ");
    }
    output[strlen(output) - 1] = '\0'; // Remove last space
}

void translate_to_english(const char *input, char *output) {
    char *token = strtok(input, " ");
    output[0] = '\0'; // Initialize output string to empty

    while (token != NULL) {
        int found = 0;
        for (int i = 0; i < ALIEN_VOCAB_SIZE; i++) {
            if (strcmp(token, dictionary[i].alien) == 0) {
                strcat(output, dictionary[i].english);
                strcat(output, " "); // Add a space between words
                found = 1;
                break;
            }
        }
        if (!found) {
            strcat(output, token); // Keep original word if no translation
            strcat(output, " ");
        }
        token = strtok(NULL, " ");
    }
    output[strlen(output) - 1] = '\0'; // Remove last space
}

int main() {
    char input[MAX_LENGTH];
    char output[MAX_LENGTH];

    // Initialize the translation dictionary
    initialize_dictionary();

    printf("Welcome to the Alien Language Translator!\n");
    printf("Enter '0' to exit.\n");

    while (1) {
        printf("\nEnter text to translate to Alien Language: ");
        fgets(input, MAX_LENGTH, stdin);

        // Remove newline character from input
        input[strcspn(input, "\n")] = 0;

        if (strcmp(input, "0") == 0) {
            break;
        }

        translate_to_alien(input, output);
        printf("Alien Language: %s\n", output);

        // Translate back to English
        printf("Translating back to English:\n");
        translate_to_english(output, input);
        printf("English Text: %s\n", input);
    }

    printf("Thank you for using the Alien Language Translator! Goodbye!\n");
    return 0;
}