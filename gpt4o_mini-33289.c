//GPT-4o-mini DATASET v1.0 Category: Alien Language Translator ; Style: relaxed
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_WORD_LENGTH 50
#define MAX_SENTENCE_LENGTH 256
#define MAX_TRANSLATIONS 10

// Structure to hold English to Alien translations
typedef struct {
    char *englishWord;
    char *alienWord;
} Translation;

// Function to initialize translations
void initTranslations(Translation translations[]) {
    translations[0] = (Translation){"hello", "zork"};
    translations[1] = (Translation){"world", "blip"};
    translations[2] = (Translation){"friend", "gorg"};
    translations[3] = (Translation){"code", "zibb"};
    translations[4] = (Translation){"language", "xarq"};
    translations[5] = (Translation){"program", "fleep"};
    translations[6] = (Translation){"computer", "womp"};
    translations[7] = (Translation){"fun", "glee"};
    translations[8] = (Translation){"science", "quawk"};
    translations[9] = (Translation){"universe", "woosh"};
}

// Function to translate a word from English to Alien
char* translateWord(char *word, Translation translations[], int numTranslations) {
    for (int i = 0; i < numTranslations; i++) {
        if (strcmp(word, translations[i].englishWord) == 0) {
            return translations[i].alienWord;
        }
    }
    return word;  // Return the word as is if no translation is found
}

// Function to translate an entire sentence
void translateSentence(char *sentence, Translation translations[], int numTranslations) {
    char *token;
    char translatedSentence[MAX_SENTENCE_LENGTH] = "";

    // Break sentence into words
    token = strtok(sentence, " ");
    while (token != NULL) {
        char *alienWord = translateWord(token, translations, numTranslations);
        strcat(translatedSentence, alienWord);
        strcat(translatedSentence, " ");  // Add space after each translated word
        token = strtok(NULL, " ");
    }

    // Print the translated sentence
    printf("Alien Translation: %s\n", translatedSentence);
}

int main() {
    Translation translations[MAX_TRANSLATIONS];
    char sentence[MAX_SENTENCE_LENGTH];

    // Initialize translations
    initTranslations(translations);

    printf("Welcome to the Alien Language Translator!\n");
    printf("Enter a sentence in English (max %d characters):\n", MAX_SENTENCE_LENGTH);
    fgets(sentence, MAX_SENTENCE_LENGTH, stdin);

    // Remove the newline character from the input
    sentence[strcspn(sentence, "\n")] = 0;

    // Translate the sentence
    translateSentence(sentence, translations, MAX_TRANSLATIONS);

    return 0;
}