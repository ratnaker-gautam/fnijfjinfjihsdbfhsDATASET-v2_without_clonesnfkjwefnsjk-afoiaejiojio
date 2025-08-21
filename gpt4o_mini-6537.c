//GPT-4o-mini DATASET v1.0 Category: Alien Language Translator ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT_LENGTH 256
#define MAX_ALIEN_LENGTH 512
#define ALIEN_DICTIONARY_SIZE 26

typedef struct {
    char *earthWord;
    char *alienWord;
} DictionaryEntry;

DictionaryEntry alienDictionary[ALIEN_DICTIONARY_SIZE];

// Function to initialize the alien dictionary
void initializeDictionary() {
    alienDictionary[0] = (DictionaryEntry){"hello", "grok"};
    alienDictionary[1] = (DictionaryEntry){"world", "blorg"};
    alienDictionary[2] = (DictionaryEntry){"friend", "zelt"};
    alienDictionary[3] = (DictionaryEntry){"goodbye", "slurp"};
    alienDictionary[4] = (DictionaryEntry){"food", "munch"};
    alienDictionary[5] = (DictionaryEntry){"water", "glib"};
    alienDictionary[6] = (DictionaryEntry){"love", "farp"};
    alienDictionary[7] = (DictionaryEntry){"life", "kree"};
    alienDictionary[8] = (DictionaryEntry){"peace", "zwi"};
    alienDictionary[9] = (DictionaryEntry){"happy", "buzz"};
    alienDictionary[10] = (DictionaryEntry){"danger", "krash"};
    alienDictionary[11] = (DictionaryEntry){"help", "zorp"};
    alienDictionary[12] = (DictionaryEntry){"work", "pluck"};
    alienDictionary[13] = (DictionaryEntry){"play", "thrip"};
    alienDictionary[14] = (DictionaryEntry){"love", "beep"};
    alienDictionary[15] = (DictionaryEntry){"tree", "grog"};
    alienDictionary[16] = (DictionaryEntry){"sky", "ploop"};
    alienDictionary[17] = (DictionaryEntry){"star", "twink"};
    alienDictionary[18] = (DictionaryEntry){"moon", "bloop"};
    alienDictionary[19] = (DictionaryEntry){"sun", "zing"};
    alienDictionary[20] = (DictionaryEntry){"night", "dawn"};
    alienDictionary[21] = (DictionaryEntry){"earth", "plank"};
    alienDictionary[22] = (DictionaryEntry){"home", "flib"};
    alienDictionary[23] = (DictionaryEntry){"music", "drumz"};
    alienDictionary[24] = (DictionaryEntry){"dance", "swoop"};
    alienDictionary[25] = (DictionaryEntry){"journey", "trav"};
}

// Function to translate a single earth word to alien language
char* translateToAlien(const char* earthWord) {
    for (int i = 0; i < ALIEN_DICTIONARY_SIZE; i++) {
        if (strcmp(alienDictionary[i].earthWord, earthWord) == 0) {
            return alienDictionary[i].alienWord;
        }
    }
    return NULL; // Return NULL if no translation found
}

// Function to translate a given sentence into alien language
void translateSentence(const char* earthSentence, char* alienSentence) {
    char word[MAX_INPUT_LENGTH];
    int position = 0;
    int sentenceLength = strlen(earthSentence);
    int j = 0;

    for (int i = 0; i <= sentenceLength; i++) {
        if (earthSentence[i] == ' ' || earthSentence[i] == '\0') {
            word[position] = '\0'; // Null terminate the word
            char* alienWord = translateToAlien(word);
            if (alienWord) {
                j += sprintf(alienSentence + j, "%s ", alienWord);
            } else {
                j += sprintf(alienSentence + j, "%s ", word);
            }
            position = 0; // Reset position for next word
        } else {
            word[position++] = earthSentence[i];
        }
    }
    alienSentence[j - 1] = '\0'; // Remove the last space and null terminator
}

// Main function to drive the translator
int main() {
    char earthSentence[MAX_INPUT_LENGTH];
    char alienSentence[MAX_ALIEN_LENGTH];

    // Initialize the alien dictionary
    initializeDictionary();

    printf("Welcome to the Earth to Alien Language Translator!\n");
    printf("Please enter a sentence in Earth language:\n");
    fgets(earthSentence, MAX_INPUT_LENGTH, stdin);
    
    // Remove newline character from input sentence
    earthSentence[strcspn(earthSentence, "\n")] = '\0';

    // Translate the sentence
    translateSentence(earthSentence, alienSentence);

    // Display the result
    printf("Translated Alien Sentence: %s\n", alienSentence);
    
    return 0;
}