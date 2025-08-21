//GPT-4o-mini DATASET v1.0 Category: Word Frequency Counter ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LEN 100

// Structure to hold words and their frequencies
typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} WordCount;

// Function prototypes
void toLowerCase(char *str);
int isUniqueWord(WordCount wordCounts[], char *word, int totalWords);
void addWord(WordCount wordCounts[], char *word, int *totalWords);
void printWordCounts(WordCount wordCounts[], int totalWords);

int main() {
    // Enter the realm of counting words, where foes of silence fall!
    char text[10000];
    WordCount wordCounts[MAX_WORDS];
    int totalWords = 0;
    char *token;

    printf("🌀 Welcome to the Word Frequency Counter! 🌀\n");
    printf("🌌 Enter a block of text (end with Ctrl+D):\n");

    // Read until end-of-file (Ctrl+D in Linux)
    while (fgets(text, sizeof(text), stdin)) {
        // Converting every character in the incoming text to lower case!
        toLowerCase(text);
        // Tokenizing the string based on whitespace
        token = strtok(text, " \n\r\t,.!?;:'\"()[]");

        while (token != NULL) {
            if (isUniqueWord(wordCounts, token, totalWords)) {
                addWord(wordCounts, token, &totalWords);
            }
            token = strtok(NULL, " \n\r\t,.!?;:'\"()[]");
        }
    }

    // Printing the word counts in an enchanted order
    printWordCounts(wordCounts, totalWords);
    
    return 0;
}

// 🧙‍♂️Cast spell of lower case transformation on the string!
void toLowerCase(char *str) {
    while (*str) {
        *str = tolower((unsigned char)*str);
        str++;
    }
}

// 🕵️‍♀️Detect if the word has graced us with its presence yet!
int isUniqueWord(WordCount wordCounts[], char *word, int totalWords) {
    for (int i = 0; i < totalWords; i++) {
        if (strcmp(wordCounts[i].word, word) == 0) {
            return 0; // It’s an impostor!
        }
    }
    return 1; // Truly unique, worthy of recognition!
}

// 🎶Add the noble word with its count to our ever-expanding archive!
void addWord(WordCount wordCounts[], char *word, int *totalWords) {
    if (*totalWords < MAX_WORDS) {
        strcpy(wordCounts[*totalWords].word, word);
        wordCounts[*totalWords].count = 1; // The first time we meet!
        (*totalWords)++;
    } else {
        printf("⚠️ Exceeded maximal word entry count! ⚠️\n");
    }
}

// 🔍Look upon the wisdom of the collected words!
void printWordCounts(WordCount wordCounts[], int totalWords) {
    printf("\n✨ Magical Word Frequencies Revealed ✨\n");

    for (int i = 0; i < totalWords; i++) {
        printf("📜 %s: %d\n", wordCounts[i].word, wordCounts[i].count);
    }

    if (totalWords == 0) {
        printf("🤷 No words to count were detected!\n");
    } else {
        printf("✨ End of the word counting adventure! ✨\n");
    }
}