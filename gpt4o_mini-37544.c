//GPT-4o-mini DATASET v1.0 Category: Cat Language Translator ; Style: energetic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_INPUT_LENGTH 256
#define MAX_VOCAB_LENGTH 50

// Cat language vocabulary
const char *vocab[][2] = {
    {"hello", "meow"},
    {"friend", "furry buddy"},
    {"food", "noms"},
    {"sleep", "catnap"},
    {"play", "chase the sun"},
    {"yes", "purrhaps"},
    {"no", "hisss"},
    {"bye", "pawsitive vibes"},
    {"love", "cat cuddles"},
    {"happy", "purrfectly content"},
    {"sad", "whisker droop"},
};

void translateToCatLanguage(char *input) {
    // Tokenize the input string for translation
    char *token = strtok(input, " ");
    while (token != NULL) {
        int translated = 0;
        // Translate each token
        for (int i = 0; i < sizeof(vocab) / sizeof(vocab[0]); i++) {
            if (strcmp(token, vocab[i][0]) == 0) {
                printf("%s ", vocab[i][1]);
                translated = 1;
                break;
            }
        }
        // If no translation is found, keep the original word
        if (!translated) {
            printf("%s ", token);
        }
        token = strtok(NULL, " ");
    }
    printf("\n");
}

int main() {
    char input[MAX_INPUT_LENGTH];

    printf("Welcome to the Cat Language Translator! 🐾✨\n");
    printf("Enter a sentence (type 'exit' to quit):\n");

    while (1) {
        printf("> ");
        fgets(input, MAX_INPUT_LENGTH, stdin);

        // Remove the newline character from fgets
        input[strcspn(input, "\n")] = 0;

        // Check for exit condition
        if (strcmp(input, "exit") == 0) {
            printf("Exiting the translator. Have a pawsitively fantastic day! 🐈💖\n");
            break;
        }

        // Translate the sentence to Cat Language
        printf("In Cat Language: ");
        translateToCatLanguage(input);
    }

    return 0;
}