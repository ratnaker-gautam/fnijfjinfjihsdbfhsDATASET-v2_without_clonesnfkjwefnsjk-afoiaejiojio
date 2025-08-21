//GEMINI-pro DATASET v1.0 Category: Word Count Tool ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100

// Function to count the number of words in a string
int countWords(char *string) {
    int wordCount = 0;
    int inWord = 0;

    for (int i = 0; string[i] != '\0'; i++) {
        if (isalpha(string[i]) || string[i] == '_') {
            if (!inWord) {
                wordCount++;
                inWord = 1;
            }
        } else {
            inWord = 0;
        }
    }

    return wordCount;
}

// Function to find the longest word in a string
char *findLongestWord(char *string) {
    char *longestWord = NULL;
    int longestWordLength = 0;

    char *start = string;
    char *end = string;

    while (*end != '\0') {
        if (isalpha(*end) || *end == '_') {
            end++;
        } else {
            int wordLength = end - start;
            if (wordLength > longestWordLength) {
                longestWordLength = wordLength;
                longestWord = start;
            }

            start = end + 1;
            end = start;
        }
    }

    int wordLength = end - start;
    if (wordLength > longestWordLength) {
        longestWordLength = wordLength;
        longestWord = start;
    }

    return longestWord;
}

// Function to find the most frequent word in a string
char *findMostFrequentWord(char *string) {
    char *mostFrequentWord = NULL;
    int mostFrequentWordCount = 0;

    char *words[MAX_WORD_LENGTH];
    int wordCounts[MAX_WORD_LENGTH];

    int wordIndex = 0;
    char *start = string;
    char *end = string;

    while (*end != '\0') {
        if (isalpha(*end) || *end == '_') {
            end++;
        } else {
            int wordLength = end - start;
            char *word = malloc(wordLength + 1);
            strncpy(word, start, wordLength);
            word[wordLength] = '\0';

            int found = 0;
            for (int i = 0; i < wordIndex; i++) {
                if (strcmp(word, words[i]) == 0) {
                    wordCounts[i]++;
                    found = 1;
                    break;
                }
            }

            if (!found) {
                words[wordIndex] = word;
                wordCounts[wordIndex] = 1;
                wordIndex++;
            }

            start = end + 1;
            end = start;
        }
    }

    int wordLength = end - start;
    char *word = malloc(wordLength + 1);
    strncpy(word, start, wordLength);
    word[wordLength] = '\0';

    int found = 0;
    for (int i = 0; i < wordIndex; i++) {
        if (strcmp(word, words[i]) == 0) {
            wordCounts[i]++;
            found = 1;
            break;
        }
    }

    if (!found) {
        words[wordIndex] = word;
        wordCounts[wordIndex] = 1;
        wordIndex++;
    }

    for (int i = 0; i < wordIndex; i++) {
        if (wordCounts[i] > mostFrequentWordCount) {
            mostFrequentWordCount = wordCounts[i];
            mostFrequentWord = words[i];
        }
    }

    return mostFrequentWord;
}

int main() {
    char *string = "This is a test string to count the number of words, find the longest word, and find the most frequent word.";

    // Count the number of words in the string
    int wordCount = countWords(string);
    printf("Number of words: %d\n", wordCount);

    // Find the longest word in the string
    char *longestWord = findLongestWord(string);
    printf("Longest word: %s\n", longestWord);

    // Find the most frequent word in the string
    char *mostFrequentWord = findMostFrequentWord(string);
    printf("Most frequent word: %s\n", mostFrequentWord);

    return 0;
}