//GPT-4o-mini DATASET v1.0 Category: Alien Language Translator ; Style: happy
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define BUFFER_SIZE 256
#define ALIEN_LANGUAGE "Alien Language"

void translate_to_alien(char *input, char *output) {
    int i, j = 0;

    // Let's turn every letter into something out of this world!
    for(i = 0; i < strlen(input); i++) {
        char ch = input[i];
        
        // Transform vowels with a fun twist
        if(ch == 'a' || ch == 'A') {
            output[j++] = 'Z';
        } else if(ch == 'e' || ch == 'E') {
            output[j++] = 'Y';
        } else if(ch == 'i' || ch == 'I') {
            output[j++] = 'X';
        } else if(ch == 'o' || ch == 'O') {
            output[j++] = 'W';
        } else if(ch == 'u' || ch == 'U') {
            output[j++] = 'V';
        } else if(isalpha(ch)) {
            // Rotate consonants forward by one
            output[j++] = ch + 1;
        } else {
            // Just copy over spaces and punctuation
            output[j++] = ch;
        }
    }

    // Null terminate the output string
    output[j] = '\0';
}

void print_welcome_message() {
    printf("🌌 Welcome to the Fantastic Alien Language Translator! 🌌\n");
    printf("✨ Let's turn your Earthly phrases into something extraterrestrial! ✨\n");
    printf("--------------------------------------------------------------\n");
}

int main() {
    char input[BUFFER_SIZE], output[BUFFER_SIZE];

    print_welcome_message(); // Print the welcome message

    // Prompt the user for input
    printf("🌠 Enter a phrase in English: ");
    fgets(input, BUFFER_SIZE, stdin);

    // Remove the newline character if exists
    input[strcspn(input, "\n")] = '\0';

    // Translate the input string to alien
    translate_to_alien(input, output);

    // Print the translated string
    printf("🚀 In %s, your phrase is: %s 🚀\n", ALIEN_LANGUAGE, output);
    printf("💫 Thank you for using the alien translator! Until next time! 💫\n");

    return 0; // Success!
}