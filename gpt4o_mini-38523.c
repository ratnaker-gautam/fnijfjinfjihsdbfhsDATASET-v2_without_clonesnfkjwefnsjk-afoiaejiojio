//GPT-4o-mini DATASET v1.0 Category: Spell checking ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_WORD_LENGTH 100
#define DICTIONARY_FILE "dictionary.txt"

bool loadDictionary(const char *dictionary[], int maxWords) {
    FILE *file = fopen(DICTIONARY_FILE, "r");
    if (!file) {
        printf("Error: Could not open dictionary file.\n");
        return false;
    }

    int count = 0;
    while (count < maxWords && fscanf(file, "%s", (char *)dictionary[count]) == 1) {
        count++;
    }
    fclose(file);
    return true;
}

bool isWordInDictionary(const char *word, const char *dictionary[], int maxWords) {
    for (int i = 0; i < maxWords; i++) {
        if (dictionary[i] && strcmp(word, dictionary[i]) == 0) {
            return true;
        }
    }
    return false;
}

void spellCheck(const char *text, const char *dictionary[], int maxWords) {
    char *token;
    char *textCopy = strdup(text);
    token = strtok(textCopy, " .,;!?\n");

    printf("Misspelled words:\n");
    while (token != NULL) {
        if (!isWordInDictionary(token, dictionary, maxWords)) {
            printf("%s\n", token);
        }
        token = strtok(NULL, " .,;!?\n");
    }
    free(textCopy);
}

int main(int argc, char *argv[]) {
    const int MAX_DICTIONARY_WORDS = 1000;
    const char *dictionary[MAX_DICTIONARY_WORDS];  
   
    for (int i = 0; i < MAX_DICTIONARY_WORDS; i++) {
        dictionary[i] = malloc(MAX_WORD_LENGTH * sizeof(char));
    }

    if (!loadDictionary(dictionary, MAX_DICTIONARY_WORDS)) {
        return 1;
    }

    char *inputText = NULL;
    size_t len = 0;

    printf("Enter text for spell checking (type 'exit' to quit):\n");

    while (true) {
        getline(&inputText, &len, stdin);
        if (strcmp(inputText, "exit\n") == 0) {
            break;
        }
        spellCheck(inputText, dictionary, MAX_DICTIONARY_WORDS);
    }

    for (int i = 0; i < MAX_DICTIONARY_WORDS; i++) {
        free((void *)dictionary[i]);
    }
    free(inputText);

    return 0;
}