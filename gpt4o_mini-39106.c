//GPT-4o-mini DATASET v1.0 Category: Cat Language Translator ; Style: recursive
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_WORD_LENGTH 20
#define MAX_SENTENCE_LENGTH 100
#define MAX_TRANSLATION_LENGTH 300

// Function prototypes
void translateSentence(char *sentence, char *translation);
void translateWord(char *word, char *translatedWord);
bool isEndOfSentence(char c);
void appendTranslation(char *translation, const char *newTranslation);

// English to Cat Language vocabulary
const char *dictionary[][2] = {
    {"hello", "meow"},
    {"world", "purr"},
    {"cat", "feline"},
    {"dog", "bark"},
    {"happy", "pounce"},
    {"sad", "scratch"},
    {"friend", "whisker"},
    {"is", "naps"},
    {"the", "fluffy"},
    {"and", "paw"},
    {"i", "meowmeow"},
    {"you", "purrpurr"},
    {"like", "furry"},
    {"eat", "munch"},
    {"run", "chase"},
    {"sleep", "snooze"},
    {"time", "napnap"},
    {NULL, NULL} // End of dictionary
};

void translateWord(char *word, char *translatedWord) {
    for (int i = 0; dictionary[i][0] != NULL; i++) {
        if (strcmp(word, dictionary[i][0]) == 0) {
            strcpy(translatedWord, dictionary[i][1]);
            return;
        }
    }
    // If the word is not found, keep it unchanged
    strcpy(translatedWord, word);
}

void translateSentence(char *sentence, char *translation) {
    char *word = strtok(sentence, " ");
    
    if (word == NULL) {
        return; // Base case: no more words to translate
    }
    
    char translatedWord[MAX_WORD_LENGTH];
    translateWord(word, translatedWord);
    
    appendTranslation(translation, translatedWord);
    translateSentence(NULL, translation); // Recursive call
    
    char nextWord[MAX_WORD_LENGTH];
    while ((word = strtok(NULL, " ")) != NULL) {
        translateWord(word, translatedWord);
        appendTranslation(translation, translatedWord);
    }
}

bool isEndOfSentence(char c) {
    return (c == '.' || c == '?' || c == '!');
}

void appendTranslation(char *translation, const char *newTranslation) {
    if (strlen(translation) > 0) {
        strcat(translation, " "); // Add space if translation is not empty
    }
    strcat(translation, newTranslation);
}

int main() {
    char sentence[MAX_SENTENCE_LENGTH];
    char translation[MAX_TRANSLATION_LENGTH] = "";

    printf("Enter a sentence in English (end with '.'): ");
    fgets(sentence, MAX_SENTENCE_LENGTH, stdin);
    
    // Remove newline character
    sentence[strcspn(sentence, "\n")] = 0; 

    translation[0] = '\0'; // Initialize translation string
    translateSentence(sentence, translation);

    printf("Cat Language Translation: %s\n", translation);

    return 0;
}