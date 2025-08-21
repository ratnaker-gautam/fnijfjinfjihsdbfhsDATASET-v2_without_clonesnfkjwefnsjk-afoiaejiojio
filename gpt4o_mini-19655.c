//GPT-4o-mini DATASET v1.0 Category: Cat Language Translator ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT 256
#define MAX_WORDS 50

const char *englishWords[] = {
    "hello", "cat", "dog", "fish", "play", "food", "sleep", "happy", "friend", "love"
};

const char *catWords[] = {
    "meow", "purr", "bark", "splash", "paw", "treat", "nap", "pounce", "whisker", "furry"
};

void initialize() {
    printf("Welcome to the Cat Language Translator 3000!\n");
    printf("You can translate English sentences to Cat Language and vice versa.\n");
    printf("Type 'exit' to quit the translator.\n");
}

void englishToCat(const char *input) {
    char *token = strtok(input, " ");
    printf("Cat Language: ");
    
    while (token != NULL) {
        int found = 0;
        for (int i = 0; i < sizeof(englishWords) / sizeof(englishWords[0]); i++) {
            if (strcasecmp(token, englishWords[i]) == 0) {
                printf("%s ", catWords[i]);
                found = 1;
                break;
            }
        }
        if (!found) {
            printf("%s ", token); // If no translation, keep the original word
        }
        token = strtok(NULL, " ");
    }
    printf("\n");
}

void catToEnglish(const char *input) {
    char *token = strtok(input, " ");
    printf("English: ");
    
    while (token != NULL) {
        int found = 0;
        for (int i = 0; i < sizeof(catWords) / sizeof(catWords[0]); i++) {
            if (strcasecmp(token, catWords[i]) == 0) {
                printf("%s ", englishWords[i]);
                found = 1;
                break;
            }
        }
        if (!found) {
            printf("%s ", token); // If no translation, keep the original word
        }
        token = strtok(NULL, " ");
    }
    printf("\n");
}

int main() {
    char input[MAX_INPUT];

    initialize();

    while (1) {
        printf("Enter a sentence (or 'exit' to quit): ");
        fgets(input, MAX_INPUT, stdin);
        input[strcspn(input, "\n")] = '\0'; // Remove newline character

        if (strcasecmp(input, "exit") == 0) {
            break;
        }

        if (strstr(input, "meow") || strstr(input, "purr")) {
            catToEnglish(input);
        } else {
            englishToCat(input);
        }
    }

    printf("Thank you for using the Cat Language Translator 3000! Goodbye!\n");
    return 0;
}