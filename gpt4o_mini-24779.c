//GPT-4o-mini DATASET v1.0 Category: Cat Language Translator ; Style: thoughtful
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define MAX_WORD_LENGTH 100
#define NUM_WORDS 10

// Structure to hold words and their translations
typedef struct {
    char *english;
    char *catLanguage;
} Translation;

// Function to translate a word into Cat Language
char* translateWord(char *word, Translation translations[], int size) {
    for (int i = 0; i < size; i++) {
        if (strcmp(word, translations[i].english) == 0) {
            return translations[i].catLanguage;
        }
    }
    // No translation found, return the original word with a 'meow'
    static char result[MAX_WORD_LENGTH + 5];
    snprintf(result, sizeof(result), "%s meow", word);
    return result;
}

// Function to convert entire sentence to Cat Language
void translateSentence(char *sentence, Translation translations[], int size) {
    char *word;
    char translatedSentence[MAX_LINE_LENGTH];
    translatedSentence[0] = '\0'; // Initialize to empty string

    word = strtok(sentence, " ");
    while (word != NULL) {
        char *translatedWord = translateWord(word, translations, size);
        strcat(translatedSentence, translatedWord);
        strcat(translatedSentence, " ");
        word = strtok(NULL, " ");
    }

    printf("Cat Language Translation: %s\n", translatedSentence);
}

int main() {
    Translation translations[NUM_WORDS] = {
        {"hello", "meowlo"},
        {"friend", "furrriend"},
        {"love", "purrloves"},
        {"dog", "woofpaws"},
        {"food", "purrfood"},
        {"sleep", "napnap"},
        {"play", "pawlay"},
        {"happy", "purrhappy"},
        {"mouse", "nibbler"},
        {"cat", "kitteh"}
    };

    char input[MAX_LINE_LENGTH];

    printf("Welcome to the Cat Language Translator!\n");
    printf("Enter a sentence in English (or 'exit' to quit):\n");

    while (1) {
        printf("> ");
        fgets(input, MAX_LINE_LENGTH, stdin);
        // Remove newline character from the input
        input[strcspn(input, "\n")] = 0;

        if (strcmp(input, "exit") == 0) {
            printf("Exiting Cat Language Translator. Meow!\n");
            break;
        }

        translateSentence(input, translations, NUM_WORDS);
    }

    return 0;
}