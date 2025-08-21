//GPT-4o-mini DATASET v1.0 Category: Alien Language Translator ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 256
#define DICTIONARY_SIZE 10

typedef struct {
    char *english;
    char *alien;
} DictionaryEntry;

DictionaryEntry alienDictionary[DICTIONARY_SIZE] = {
    {"hello", "glbort"},
    {"peace", "zunqar"},
    {"friend", "qribal"},
    {"love", "zephyr"},
    {"earth", "briga"},
    {"star", "luphar"},
    {"light", "gornik"},
    {"moon", "shlitha"},
    {"water", "quorth"},
    {"happy", "vunzal"}
};

void initializeDictionary() {
    for (int i = 0; i < DICTIONARY_SIZE; i++) {
        alienDictionary[i].english = alienDictionary[i].english;
        alienDictionary[i].alien = alienDictionary[i].alien;
    }
}

char *translateToAlien(char *input) {
    for (int i = 0; i < DICTIONARY_SIZE; i++) {
        if (strcasecmp(input, alienDictionary[i].english) == 0) {
            return alienDictionary[i].alien;
        }
    }
    return input;  // Return the original word if not found
}

void translateSentence(char *sentence) {
    char *token;
    char output[MAX_LENGTH] = "";
    char temp[MAX_LENGTH];

    token = strtok(sentence, " ");
    
    while (token != NULL) {
        char *translation = translateToAlien(token);
        strcat(output, translation);
        strcat(output, " ");
        token = strtok(NULL, " ");
    }

    printf("Translated to Alien Language: %s\n", output);
}

int main() {
    char inputSentence[MAX_LENGTH];

    initializeDictionary();

    printf("Welcome to the Alien Language Translator!\n");
    printf("Please enter a sentence in English (or type 'exit' to quit):\n");

    while (1) {
        printf("> ");
        fgets(inputSentence, MAX_LENGTH, stdin);
        inputSentence[strcspn(inputSentence, "\n")] = 0;  // Remove trailing newline

        if (strcasecmp(inputSentence, "exit") == 0) {
            printf("Thank you for using the Translator! Until next time.\n");
            break;
        }

        translateSentence(inputSentence);
    }

    return 0;
}