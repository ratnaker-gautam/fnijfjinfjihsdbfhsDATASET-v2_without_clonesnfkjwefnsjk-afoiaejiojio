//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

// Define the alien language dictionary
#define ALIEN_DICTIONARY_SIZE 10
#define ALIEN_WORD_LENGTH 5

struct alienWord {
    char word[ALIEN_WORD_LENGTH];
    char translation[20];
};

struct alienWord alienDictionary[ALIEN_DICTIONARY_SIZE] = {
    {"gloop", "hello"},
    {"flar", "world"},
    {"zib", "how"},
    {"ploob", "are"},
    {"yab", "you"},
    {"dab", "doing"},
    {"kloob", "today"},
    {"shib", "goodbye"},
    {"jib", "thank"},
    {"fib", "please"}
};

// Function to translate alien language to English
void translateAlienLanguage(char* alienWord) {
    int i;
    for (i = 0; i < ALIEN_DICTIONARY_SIZE; i++) {
        if (strcmp(alienDictionary[i].word, alienWord) == 0) {
            printf("%s\n", alienDictionary[i].translation);
            return;
        }
    }
    printf("Sorry, I don't understand '%s'.\n", alienWord);
}

// Function to tokenize the input sentence
void tokenizeSentence(char* sentence, char** tokens) {
    int i, j;
    char* token;
    for (i = 0, j = 0; sentence[j]!= '\0'; j++) {
        if (isspace(sentence[j])) {
            sentence[j] = '\0';
            tokens[i++] = &sentence[j + 1];
        }
    }
    tokens[i] = NULL;
}

// Main function to run the alien language translator
int main() {
    char sentence[100];
    char* tokens[100];
    printf("Enter a sentence in alien language: ");
    fgets(sentence, 100, stdin);
    tokenizeSentence(sentence, tokens);
    int numTokens = 0;
    while (tokens[numTokens]!= NULL) {
        numTokens++;
    }
    for (int i = 0; i < numTokens; i++) {
        char* token = tokens[i];
        if (strlen(token) == ALIEN_WORD_LENGTH) {
            translateAlienLanguage(token);
        }
    }
    return 0;
}