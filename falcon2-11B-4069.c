//Falcon2-11B DATASET v1.0 Category: Spell checking ; Style: puzzling
#include <stdio.h>
#include <string.h>

// Function to check if a word is present in the dictionary
int isWordPresent(char* word, char* dictionary) {
    int len = strlen(dictionary);
    int i;

    for (i = 0; i < len; i++) {
        if (strcmp(dictionary + i, word) == 0) {
            return 1;
        }
    }

    return 0;
}

// Function to check if a sentence is spelled correctly
int isSentenceSpelledCorrectly(char* sentence, char* dictionary) {
    int len = strlen(sentence);
    int i;

    // Split the sentence into words
    char** words = (char**)malloc(len * sizeof(char*));
    for (i = 0; i < len; i++) {
        words[i] = (char*)malloc((strlen(sentence) + 1) * sizeof(char));
        strcpy(words[i], sentence + i);
    }

    // Check each word
    int j;
    for (i = 0; i < len; i++) {
        if (isWordPresent(words[i], dictionary) == 0) {
            return 0;
        }
    }

    for (j = 0; j < len; j++) {
        free(words[j]);
    }
    free(words);

    return 1;
}

int main() {
    char* sentence = "Hello, world! This is a sample sentence.";
    char* dictionary = "hello world";

    if (isSentenceSpelledCorrectly(sentence, dictionary)) {
        printf("The sentence is spelled correctly.\n");
    } else {
        printf("The sentence is not spelled correctly.\n");
    }

    return 0;
}