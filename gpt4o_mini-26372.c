//GPT-4o-mini DATASET v1.0 Category: Alien Language Translator ; Style: happy
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_WORDS 100
#define MAX_LENGTH 50

// Define fun mapping for Earth to Alien Language
const char *earthWords[MAX_WORDS] = {
    "hello", "love", "friend", "happy", "light", "joy", "peace", "star", "music", "smile"
};

const char *alienWords[MAX_WORDS] = {
    "greeting", "zaren", "konka", "happit", "lumis", "joylux", "paxel", "starium", "melodio", "grinok"
};

// Function to translate a single Earth word to Alien language
const char* translateWord(const char* word) {
    for (int i = 0; i < MAX_WORDS; ++i) {
        if (strcmp(word, earthWords[i]) == 0) {
            return alienWords[i];
        }
    }
    return word; // Return the original word if no translation is found
}

// Function to display translation process
void displayTranslation(const char* input) {
    char *token;
    char inputCopy[MAX_LENGTH * MAX_WORDS]; // Copy to prevent modifying original input
    strcpy(inputCopy, input);

    printf("\nTranslating your message...\n");
    printf("Your Input: %s\n", input);

    token = strtok(inputCopy, " ");
    printf("Alien Translation: ");
    
    while (token != NULL) {
        const char* translatedWord = translateWord(token);
        printf("%s ", translatedWord);
        token = strtok(NULL, " ");
    }

    printf("\n\nTranslation Finished! May your words be full of happiness!\n");
}

// Main function: The happy translator hub!
int main() {
    printf("Welcome to the Happy Alien Language Translator!\n");
    printf("Let's sparkle joy across the universe by translating your words!\n");
    printf("You can type a message containing words like 'hello', 'happy', and 'love'.\n");
    printf("When you are done, just type 'exit' to leave this joyful endeavor.\n");

    while (1) {
        char input[MAX_LENGTH * MAX_WORDS];
        printf("\nPlease enter your joyful message: ");
        fgets(input, sizeof(input), stdin);
        
        // Strip newline character from input
        input[strcspn(input, "\n")] = 0;
        
        // Exit condition
        if (strcmp(input, "exit") == 0) {
            printf("Thank you for spreading happiness! Goodbye!\n");
            break;
        }

        displayTranslation(input);
    }
    
    return 0;
}