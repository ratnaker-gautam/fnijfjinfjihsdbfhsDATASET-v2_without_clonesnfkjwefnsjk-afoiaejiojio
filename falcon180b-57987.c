//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} WordFrequency;

WordFrequency words[MAX_WORDS];
int numWords = 0;

void addWord(char* word) {
    int i;
    for(i=0; i<numWords; i++) {
        if(strcmp(word, words[i].word) == 0) {
            words[i].frequency++;
            return;
        }
    }
    if(numWords == MAX_WORDS) {
        printf("Error: Maximum number of words reached.\n");
        return;
    }
    strcpy(words[numWords].word, word);
    words[numWords].frequency = 1;
    numWords++;
}

void displayWords(int player) {
    int i;
    WordFrequency* playerWords = (player == 1)? words : &words[MAX_WORDS/2];
    printf("Words for player %d:\n", player);
    for(i=0; i<MAX_WORDS/2; i++) {
        if(playerWords[i].frequency > 0) {
            printf("%s: %d\n", playerWords[i].word, playerWords[i].frequency);
        }
    }
}

int main() {
    char input[MAX_WORD_LENGTH];
    int player = 1;
    while(true) {
        printf("Player %d, enter a word:\n", player);
        fgets(input, MAX_WORD_LENGTH, stdin);
        input[strcspn(input, "\n")] = '\0'; // Remove newline character
        addWord(input);
        if(player == 1) {
            player = 2;
        } else {
            break;
        }
    }
    displayWords(1);
    displayWords(2);
    return 0;
}