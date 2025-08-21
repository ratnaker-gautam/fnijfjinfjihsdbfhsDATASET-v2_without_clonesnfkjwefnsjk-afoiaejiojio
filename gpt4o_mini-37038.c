//GPT-4o-mini DATASET v1.0 Category: Alien Language Translator ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the alien language mappings
typedef struct {
    char *english;
    char *alien;
} Translation;

Translation dictionary[] = {
    {"hello", "zog"},
    {"world", "farok"},
    {"survive", "grithar"},
    {"danger", "vask"},
    {"friend", "tril"},
    {"help", "brog"},
    {"water", "kelo"},
    {"food", "jern"},
    {"run", "skra"},
    {"hide", "lurak"},
    {"safe", "stenar"},
    {"fire", "velar"},
    {"enemy", "drakk"},
    {"life", "grath"},
    {"hope", "zenth"}
};

// Function to get alien translation from English
char* translate_to_alien(const char* english) {
    int total_translations = sizeof(dictionary) / sizeof(dictionary[0]);
    for (int i = 0; i < total_translations; i++) {
        if (strcmp(dictionary[i].english, english) == 0) {
            return dictionary[i].alien;
        }
    }
    return NULL; // Translation not found
}

// Function to display the translation menu
void display_menu() {
    printf("=========== Welcome to the Alien Translator ===========\n");
    printf("In this post-apocalyptic world, communication is key.\n");
    printf("Translating your words can help you survive!\n\n");
    printf("Available translations:\n");
    for (int i = 0; i < sizeof(dictionary) / sizeof(dictionary[0]); i++) {
        printf(" - %s -> %s\n", dictionary[i].english, dictionary[i].alien);
    }
    printf("========================================================\n");
}

// Main function to run the Alien Translator
int main() {
    char input[100];
    char *translation;

    display_menu();

    while (1) {
        printf("Enter an English word to translate (or type 'exit' to quit): ");
        fgets(input, sizeof(input), stdin);

        // Remove newline character if present
        input[strcspn(input, "\n")] = 0;

        if (strcmp(input, "exit") == 0) {
            printf("Exiting the translator. Stay safe out there!\n");
            break;
        }

        translation = translate_to_alien(input);
        
        if (translation) {
            printf("The alien translation for '%s' is: '%s'\n\n", input, translation);
        } else {
            printf("Translation for '%s' not found in the alien dictionary.\n\n", input);
        }
    }

    return 0;
}