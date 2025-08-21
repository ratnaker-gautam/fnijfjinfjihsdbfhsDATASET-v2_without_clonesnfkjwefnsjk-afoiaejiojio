//GPT-4o-mini DATASET v1.0 Category: Cat Language Translator ; Style: optimized
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_INPUT_SIZE 1024
#define MAX_WORD_LENGTH 50
#define DICTIONARY_SIZE 100

typedef struct {
    char *english;
    char *catLanguage;
} DictionaryEntry;

DictionaryEntry dictionary[DICTIONARY_SIZE];
int dictionaryCount = 0;

void addTranslation(const char *english, const char *catLanguage) {
    if (dictionaryCount < DICTIONARY_SIZE) {
        dictionary[dictionaryCount].english = strdup(english);
        dictionary[dictionaryCount].catLanguage = strdup(catLanguage);
        dictionaryCount++;
    } else {
        fprintf(stderr, "Dictionary is full!\n");
    }
}

char *translateWord(const char *word) {
    for (int i = 0; i < dictionaryCount; i++) {
        if (strcmp(word, dictionary[i].english) == 0) {
            return dictionary[i].catLanguage;
        }
    }
    return NULL; // Word not found
}

void translateSentence(const char *sentence, char *translated) {
    char *token;
    char inputCopy[MAX_INPUT_SIZE];
    strcpy(inputCopy, sentence);
    
    token = strtok(inputCopy, " ");
    translated[0] = '\0'; // Initialize translated as an empty string

    while (token != NULL) {
        char *translatedWord = translateWord(token);
        if (translatedWord != NULL) {
            strcat(translated, translatedWord);
        } else {
            strcat(translated, token); // If not found, keep the original word
        }
        strcat(translated, " "); // Add space after each word
        token = strtok(NULL, " ");
    }
}

void initDictionary() {
    addTranslation("hello", "meow");
    addTranslation("world", "purr");
    addTranslation("cat", "feline");
    addTranslation("dog", "bark meow");
    addTranslation("love", "purr purr");
    addTranslation("friend", "paw");
    addTranslation("you", "purrr");
    addTranslation("are", "meowwww");
    addTranslation("happy", "purr purr purr");
    addTranslation("sad", "meowww");
}

void freeDictionary() {
    for (int i = 0; i < dictionaryCount; i++) {
        free(dictionary[i].english);
        free(dictionary[i].catLanguage);
    }
}

int main() {
    char input[MAX_INPUT_SIZE];
    char translated[MAX_INPUT_SIZE];

    initDictionary();

    printf("Enter a sentence to translate to Cat Language:\n");
    fgets(input, MAX_INPUT_SIZE, stdin);
    input[strcspn(input, "\n")] = 0; // Remove trailing newline

    translateSentence(input, translated);

    printf("Translated to Cat Language: %s\n", translated);

    freeDictionary();
    return 0;
}