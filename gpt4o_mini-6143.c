//GPT-4o-mini DATASET v1.0 Category: Cat Language Translator ; Style: minimalist
#include <stdio.h>
#include <string.h>

#define MAX_WORD_LENGTH 50
#define MAX_NUM_WORDS 10
#define DICTIONARY_SIZE 6

// Function to translate an English word into Cat Language
const char* translate(const char* word) {
    // The translation dictionary
    const char* dictionary[DICTIONARY_SIZE][2] = {
        {"hello", "meow"},
        {"friend", "purr"},
        {"cat", "feline"},
        {"food", "noms"},
        {"play", "paw-some"},
        {"sleep", "snooze"}
    };

    // Iterate over the dictionary to find the word
    for (int i = 0; i < DICTIONARY_SIZE; i++) {
        if (strcmp(word, dictionary[i][0]) == 0) {
            return dictionary[i][1];
        }
    }

    // If word not found, return original word
    return word;
}

int main() {
    char input[MAX_WORD_LENGTH * MAX_NUM_WORDS];
    char* token;

    printf("Welcome to the Cat Language Translator! Type your phrase (max 10 words):\n");
    fgets(input, sizeof(input), stdin);

    printf("In Cat Language: ");

    // Tokenize input and translate each word
    token = strtok(input, " \n");
    int word_count = 0;

    while (token != NULL && word_count < MAX_NUM_WORDS) {
        const char* translated_word = translate(token);
        printf("%s ", translated_word);
        token = strtok(NULL, " \n");
        word_count++;
    }
    printf("\n");

    return 0;
}