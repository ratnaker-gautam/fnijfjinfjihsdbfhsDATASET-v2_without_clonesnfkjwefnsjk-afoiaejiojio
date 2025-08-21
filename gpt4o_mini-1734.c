//GPT-4o-mini DATASET v1.0 Category: Alien Language Translator ; Style: relaxed
#include <stdio.h>
#include <string.h>
#include <ctype.h>

// Define alien language transformation rules
char alien_transform(char ch) {
    switch (tolower(ch)) {
        case 'a': return '@';
        case 'e': return '3';
        case 'i': return '!';
        case 'o': return '0';
        case 'u': return 'μ'; // Greek letter mu as an alien character
        default: return ch; // return the character unchanged if it's not a vowel
    }
}

// Function to reverse the characters of a string
void reverse_string(char *str) {
    int n = strlen(str);
    for (int i = 0; i < n / 2; i++) {
        char temp = str[i];
        str[i] = str[n - i - 1];
        str[n - i - 1] = temp;
    }
}

// Function to translate a phrase to alien language
void translate_to_alien(char *phrase) {
    char *word = strtok(phrase, " ");
    while (word != NULL) {
        // Transform each word to alien language
        for (int i = 0; word[i]; i++) {
            word[i] = alien_transform(word[i]);
        }
        // Reverse the transformed word
        reverse_string(word);
        printf("%s ", word);
        // Get the next word
        word = strtok(NULL, " ");
    }
    printf("\n");
}

int main() {
    char phrase[256];

    printf("Welcome to the Alien Language Translator!\n");
    printf("Please enter a phrase in English (type 'exit' to quit):\n");

    while (1) {
        printf("> ");
        fgets(phrase, sizeof(phrase), stdin);
        
        // Remove the newline character from the input
        phrase[strcspn(phrase, "\n")] = 0;

        if (strcmp(phrase, "exit") == 0) {
            printf("Exiting the translator. May the stars be with you!\n");
            break;
        }

        printf("Translating to alien language...\n");
        translate_to_alien(phrase);
    }

    return 0;
}