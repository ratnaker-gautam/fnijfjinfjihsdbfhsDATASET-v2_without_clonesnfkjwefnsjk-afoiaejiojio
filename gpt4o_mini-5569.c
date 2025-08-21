//GPT-4o-mini DATASET v1.0 Category: Alien Language Translator ; Style: retro
#include <stdio.h>
#include <string.h>

#define MAX_LENGTH 100
#define ALIEN_COUNT 5

// Alien words dataset
const char *alienWords[ALIEN_COUNT][2] = {
    {"hello", "gortok"},
    {"world", "zargoth"},
    {"friend", "blorax"},
    {"computer", "laptarg"},
    {"code", "zintar"}
};

// Function to translate English to Alien
void translateToAlien(const char *input) {
    char word[MAX_LENGTH];
    char translated[MAX_LENGTH] = "";
    int found = 0;

    // Split input into words and translate each one
    for (int i = 0; i <= strlen(input); i++) {
        if (input[i] == ' ' || input[i] == '\0') {
            word[i] = '\0'; // null terminate the word
            found = 0; // reset found flag

            // Check against the alien dataset
            for (int j = 0; j < ALIEN_COUNT; j++) {
                if (strcmp(word, alienWords[j][0]) == 0) {
                    strcat(translated, alienWords[j][1]);
                    strcat(translated, " ");
                    found = 1;
                    break;
                }
            }

            if (!found) {
                strcat(translated, word);
                strcat(translated, " ");
            }

            memset(word, 0, sizeof(word)); // reset word buffer
            
        } else {
            word[i] = input[i]; // build the word
        }
    }

    printf("Translated to Alien: %s\n", translated);
}

// Main function
int main() {
    char input[MAX_LENGTH];
    
    printf("Welcome to the C Alien Language Translator!\n");
    printf("Enter your text (type 'exit' to quit):\n");

    while (1) {
        printf("> ");
        fgets(input, sizeof(input), stdin);
        input[strcspn(input, "\n")] = 0; // Remove trailing newline

        if (strcmp(input, "exit") == 0) {
            printf("Goodbye, Earthling!\n");
            break;
        }

        translateToAlien(input);
    }

    return 0;
}