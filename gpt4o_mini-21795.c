//GPT-4o-mini DATASET v1.0 Category: Cat Language Translator ; Style: Dennis Ritchie
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 256
#define CAT_WORDS 100

const char *englishWords[CAT_WORDS] = {
    "hello", "friend", "cat", "food", "play", "sleep", "happy", "sad", "love", "cute", 
    "purr", "meow", "scratch", "happy", "chase", "jump", "run", "walk", "sit"
};

const char *catWords[CAT_WORDS] = {
    "meow", "pawsitive", "feline", "nomnom", "pounce", "snooze", "purrfect", "mew", 
    "heartpaw", "cattastic", "purrr", "mewmew", "claw", "joyful", "zoom", "flutter", 
    "dash", "pawwalk", "plop"
};

void translateToCatLanguage(char *input, char *output) {
    char *token;
    char temp[MAX_LENGTH] = "";
    int found;

    // Convert the input to lowercase for case insensitive comparison
    for (int i = 0; input[i]; i++) {
        temp[i] = tolower(input[i]);
    }
    temp[strlen(input)] = '\0'; // Null-terminate the string

    token = strtok(temp, " ");
    while (token != NULL) {
        found = 0;
        for (int i = 0; i < CAT_WORDS; i++) {
            if (strcmp(token, englishWords[i]) == 0) {
                strcat(output, catWords[i]);
                strcat(output, " "); // Add a space between words
                found = 1;
                break;
            }
        }
        if (!found) {
            strcat(output, token);
            strcat(output, " "); // Keep unknown words as is
        }
        token = strtok(NULL, " ");
    }
}

int main() {
    char input[MAX_LENGTH];
    char output[MAX_LENGTH * 2] = ""; // Output can be twice the size of input

    printf("Welcome to the Cat Language Translator!\n");
    printf("Enter a sentence in English (or 'exit' to quit):\n");

    while (1) {
        printf("> ");
        fgets(input, MAX_LENGTH, stdin);

        // Remove the newline character from fgets input
        size_t len = strlen(input);
        if (len > 0 && input[len - 1] == '\n') {
            input[len - 1] = '\0';
        }

        // Exit if the user wants to quit
        if (strcmp(input, "exit") == 0) {
            break;
        }

        // Perform translation
        translateToCatLanguage(input, output);
        printf("Cat Language Translation: %s\n", output);

        // Reset output for next translation
        memset(output, 0, sizeof(output));
    }

    printf("Thank you for using the Cat Language Translator!\n");
    return 0;
}