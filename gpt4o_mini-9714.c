//GPT-4o-mini DATASET v1.0 Category: Cat Language Translator ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 256
#define MAX_WORDS 100
#define DICTIONARY_SIZE 10

typedef struct {
    char *englishWord;
    char *catEquivalent;
} DictionaryEntry;

DictionaryEntry dictionary[DICTIONARY_SIZE] = {
    {"hello", "meow"},
    {"cat", "purr"},
    {"dog", "woof"},
    {"friend", "paw"},
    {"food", "treat"},
    {"play", "chase"},
    {"sleep", "nap"},
    {"thank", "purrs"},
    {"yes", "mews"},
    {"no", "hiss"}
};

// Function to translate a word into Cat Language
char* translateToCat(const char* word) {
    for (int i = 0; i < DICTIONARY_SIZE; i++) {
        if (strcmp(word, dictionary[i].englishWord) == 0) {
            return dictionary[i].catEquivalent;
        }
    }
    return word; // Return the original word if no match found
}

// Function to split input line into words
int splitInputIntoWords(const char* input, char** words) {
    char* token;
    int count = 0;
    char* inputCopy = strdup(input); // Duplicate input to avoid modifying original
    token = strtok(inputCopy, " ");
    
    while (token != NULL && count < MAX_WORDS) {
        words[count++] = strdup(token); // Duplicate to avoid overlapping
        token = strtok(NULL, " ");
    }
    
    free(inputCopy); // Free duplicated input
    return count; // Return number of words
}

// Function to free allocated word memory
void freeWords(char** words, int count) {
    for (int i = 0; i < count; i++) {
        free(words[i]); // Free each word
    }
}

int main() {
    char input[MAX_LINE_LENGTH];
    char* words[MAX_WORDS];
    char output[MAX_LINE_LENGTH] = {0};

    printf("Welcome to Cat Language Translator!\n");
    printf("Enter a sentence (type 'exit' to quit):\n");

    while (1) {
        printf("> "); // Prompt user
        fgets(input, sizeof(input), stdin); // Get user input

        // Remove newline character from input
        input[strcspn(input, "\n")] = 0;

        if (strcmp(input, "exit") == 0) {
            break; // Exit loop if user types "exit"
        }

        int wordCount = splitInputIntoWords(input, words);
        for (int i = 0; i < wordCount; i++) {
            char* catWord = translateToCat(words[i]);
            // Add translated word to output, separating with spaces
            strcat(output, catWord);
            if (i < wordCount - 1) {
                strcat(output, " ");
            }
        }

        printf("Cat Language: %s\n", output); // Print translated output

        freeWords(words, wordCount); // Free allocated word memory
        memset(output, 0, sizeof(output)); // Clear output for next iteration
    }

    printf("Thank you for using the Cat Language Translator!\n");
    return 0;
}