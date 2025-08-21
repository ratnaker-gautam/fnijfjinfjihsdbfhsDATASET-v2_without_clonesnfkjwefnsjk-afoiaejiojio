//GPT-4o-mini DATASET v1.0 Category: Cat Language Translator ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_LINE_LENGTH 256
#define MAX_TRANSLATIONS 100

typedef struct {
    char* english;
    char* catLanguage;
} Translation;

Translation dictionary[MAX_TRANSLATIONS];
int translationCount = 0;

// Function to add a new translation to the dictionary
void addTranslation(const char* english, const char* catLanguage) {
    if (translationCount < MAX_TRANSLATIONS) {
        dictionary[translationCount].english = strdup(english);
        dictionary[translationCount].catLanguage = strdup(catLanguage);
        translationCount++;
    } else {
        printf("Translation dictionary is full!\n");
    }
}

// Function to translate a word from English to Cat language
const char* translateToCat(const char* english) {
    for (int i = 0; i < translationCount; i++) {
        if (strcmp(dictionary[i].english, english) == 0) {
            return dictionary[i].catLanguage;
        }
    }
    return NULL; // Word not found
}

// Function to translate a sentence to Cat language
void translateSentence(const char* sentence) {
    char* token;
    char* sentenceCopy = strdup(sentence);
    
    token = strtok(sentenceCopy, " ");
    while (token != NULL) {
        const char* translation = translateToCat(token);
        if (translation) {
            printf("%s ", translation);
        } else {
            printf("%s ", token); // Print original word if no translation
        }
        token = strtok(NULL, " ");
    }
    
    printf("\n");
    free(sentenceCopy);
}

// Function to load translations from a text file
void loadTranslations(const char* filename) {
    FILE* file = fopen(filename, "r");
    if (!file) {
        printf("Could not open file %s\n", filename);
        return;
    }
    
    char line[MAX_LINE_LENGTH];
    while (fgets(line, sizeof(line), file)) {
        char* english = strtok(line, ",");
        char* catLanguage = strtok(NULL, ",");
        if (english && catLanguage) {
            // Remove newline character from catLanguage
            catLanguage[strcspn(catLanguage, "\n")] = 0;
            addTranslation(english, catLanguage);
        }
    }
    
    fclose(file);
}

// Function to display the dictionary
void displayDictionary() {
    printf("Current translations:\n");
    for (int i = 0; i < translationCount; i++) {
        printf("%s -> %s\n", dictionary[i].english, dictionary[i].catLanguage);
    }
}

int main() {
    loadTranslations("translations.txt");
    
    // Display the loaded dictionary
    displayDictionary();

    // Sample sentences to translate
    char* sentences[] = {
        "hello world",
        "cat is cute",
        "i love programming",
        "this is a test"
    };
    
    for (int i = 0; i < sizeof(sentences) / sizeof(sentences[0]); i++) {
        printf("Translating sentence: \"%s\"\n", sentences[i]);
        translateSentence(sentences[i]);
    }

    // Free allocated memory for translations
    for (int i = 0; i < translationCount; i++) {
        free(dictionary[i].english);
        free(dictionary[i].catLanguage);
    }

    return 0;
}