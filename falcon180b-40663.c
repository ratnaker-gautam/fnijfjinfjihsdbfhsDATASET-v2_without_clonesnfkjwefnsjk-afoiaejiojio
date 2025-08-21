//Falcon-180B DATASET v1.0 Category: Spell checking ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORDS 100000
#define MAX_WORD_LENGTH 20

// Struct to hold word information
typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} Word;

// Function to compare two words (case insensitive)
int compareWords(const void *a, const void *b) {
    Word *word1 = (Word *)a;
    Word *word2 = (Word *)b;
    return strcasecmp(word1->word, word2->word);
}

// Function to check if a word is in the dictionary
bool isWord(const char *word) {
    FILE *file = fopen("dictionary.txt", "r");
    if (file == NULL) {
        return false;
    }

    char line[MAX_WORD_LENGTH];
    while (fgets(line, MAX_WORD_LENGTH, file)!= NULL) {
        if (strcasecmp(line, word) == 0) {
            fclose(file);
            return true;
        }
    }

    fclose(file);
    return false;
}

// Function to spell check a sentence
void spellCheck(char *sentence) {
    int length = strlen(sentence);

    // Tokenize the sentence
    char *token = strtok(sentence, ",.?!;:");
    while (token!= NULL) {
        int wordLength = strlen(token);
        if (wordLength > MAX_WORD_LENGTH) {
            wordLength = MAX_WORD_LENGTH;
        }

        // Convert the word to lowercase
        for (int i = 0; i < wordLength; i++) {
            token[i] = tolower(token[i]);
        }

        // Check if the word is in the dictionary
        if (!isWord(token)) {
            printf("Possible spelling error: %s\n", token);
        }

        token = strtok(NULL, ",.?!;:");
    }
}

int main() {
    char sentence[MAX_WORDS];
    printf("Enter a sentence to spell check: ");
    fgets(sentence, MAX_WORDS, stdin);
    spellCheck(sentence);
    return 0;
}