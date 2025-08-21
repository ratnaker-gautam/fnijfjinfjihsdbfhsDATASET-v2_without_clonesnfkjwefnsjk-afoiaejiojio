//Falcon-180B DATASET v1.0 Category: Browser Plugin ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#define MAX_WORDS 5000
#define MAX_WORD_LENGTH 20

struct WordFrequency {
    char word[MAX_WORD_LENGTH];
    int frequency;
};

struct WordFrequency words[MAX_WORDS];
int numWords = 0;

void addWord(char* word) {
    int i;
    for (i = 0; i < numWords; i++) {
        if (strcmp(word, words[i].word) == 0) {
            words[i].frequency++;
            return;
        }
    }
    if (numWords >= MAX_WORDS) {
        printf("Error: maximum number of words reached.\n");
        return;
    }
    strcpy(words[numWords].word, word);
    words[numWords].frequency = 1;
    numWords++;
}

void displayWords() {
    int i;
    for (i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].frequency);
    }
}

int main() {
    char input[MAX_WORD_LENGTH];
    while (1) {
        printf("Enter a word: ");
        fgets(input, MAX_WORD_LENGTH, stdin);
        input[strcspn(input, "\n")] = '\0';
        if (strcmp(input, "display") == 0) {
            displayWords();
        } else if (strcmp(input, "exit") == 0) {
            break;
        } else {
            addWord(input);
        }
    }
    return 0;
}