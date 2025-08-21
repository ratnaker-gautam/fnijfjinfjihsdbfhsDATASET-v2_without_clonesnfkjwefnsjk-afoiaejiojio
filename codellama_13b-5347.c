//Code Llama-13B DATASET v1.0 Category: Alien Language Translator ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100

// Structure to hold a word and its translation
typedef struct {
    char word[MAX_WORD_LENGTH];
    char translation[MAX_WORD_LENGTH];
} Word;

// Function to add a word and its translation to the dictionary
void addWord(Word* dictionary, char* word, char* translation) {
    strcpy(dictionary->word, word);
    strcpy(dictionary->translation, translation);
}

// Function to translate a word using the dictionary
char* translate(Word* dictionary, char* word) {
    for (int i = 0; i < MAX_WORD_LENGTH; i++) {
        if (strcmp(dictionary[i].word, word) == 0) {
            return dictionary[i].translation;
        }
    }
    return NULL;
}

int main() {
    // Initialize the dictionary
    Word dictionary[MAX_WORD_LENGTH];
    addWord(dictionary, "hello", "hallo");
    addWord(dictionary, "goodbye", "auf Wiedersehen");
    addWord(dictionary, "thank you", "dankeschön");
    addWord(dictionary, "please", "bitte");

    // Prompt the user for input
    char word[MAX_WORD_LENGTH];
    printf("Enter a word: ");
    fgets(word, MAX_WORD_LENGTH, stdin);

    // Translate the word using the dictionary
    char* translation = translate(dictionary, word);
    if (translation == NULL) {
        printf("Word not found in dictionary.\n");
    } else {
        printf("Translation: %s\n", translation);
    }

    return 0;
}