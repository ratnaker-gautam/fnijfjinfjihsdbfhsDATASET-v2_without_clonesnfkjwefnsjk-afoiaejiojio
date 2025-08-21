//GPT-4o-mini DATASET v1.0 Category: Alien Language Translator ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_BUFFER 1024
#define DICTIONARY_SIZE 10

char* alien_translate(const char* input) {
    char* translated = (char*)malloc(MAX_BUFFER * sizeof(char));
    if (!translated) {
        fprintf(stderr, "Memory allocation failed!\n");
        exit(1);
    }

    strcpy(translated, input);

    // Simple transformation to simulate 'alien' language
    for (int i = 0; translated[i] != '\0'; i++) {
        if (translated[i] >= 'a' && translated[i] <= 'z') {
            translated[i] = translated[i] + 1; // shift letter by 1
            if (translated[i] > 'z') translated[i] = 'a'; // wrap around
        }
        else if (translated[i] >= 'A' && translated[i] <= 'Z') {
            translated[i] = translated[i] + 1; // shift letter by 1
            if (translated[i] > 'Z') translated[i] = 'A'; // wrap around
        }
    }

    return translated;
}

void print_translation(const char* input, const char* translation) {
    printf("Original: %s\n", input);
    printf("Translated: %s\n", translation);
}

int main() {
    char input[MAX_BUFFER];
    char* translation;

    printf("==== Alien Language Translator ====\n");
    printf("Enter a phrase to translate (or type 'exit' to quit):\n");

    while (1) {
        printf("> ");
        fgets(input, MAX_BUFFER, stdin);
        input[strcspn(input, "\n")] = 0; // Remove newline character

        if (strcmp(input, "exit") == 0) {
            break;
        }

        translation = alien_translate(input);
        print_translation(input, translation);
        free(translation);
    }

    printf("Thank you for using the Alien Language Translator!\n");
    return 0;
}