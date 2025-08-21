//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Function to count the frequency of words in a string
void countWords(char* str) {
    int len = strlen(str);
    char* word = strtok(str, " ");
    int i = 0;
    while (word!= NULL) {
        word = strtok(NULL, " ");
        i++;
    }
    printf("Total number of words: %d\n", i);
}

// Function to find the longest word in a string
void findLongestWord(char* str) {
    int len = strlen(str);
    char* word = strtok(str, " ");
    int maxLen = 0;
    while (word!= NULL) {
        int currLen = strlen(word);
        if (currLen > maxLen) {
            maxLen = currLen;
        }
        word = strtok(NULL, " ");
    }
    printf("Longest word: %d characters\n", maxLen);
}

// Function to find the most frequent word in a string
void findMostFrequentWord(char* str) {
    int len = strlen(str);
    char* word = strtok(str, " ");
    int maxFreq = 0;
    int currFreq = 0;
    char* mostFreqWord = "";
    while (word!= NULL) {
        currFreq = 0;
        while (word!= NULL) {
            if (strcmp(word, mostFreqWord) == 0) {
                currFreq++;
            }
            word = strtok(NULL, " ");
        }
        if (currFreq > maxFreq) {
            maxFreq = currFreq;
            mostFreqWord = word;
        }
        word = strtok(NULL, " ");
    }
    printf("Most frequent word: %s (%d occurrences)\n", mostFreqWord, maxFreq);
}

int main() {
    char* inputStr = "The quick brown fox jumps over the lazy dog. The lazy dog doesn't care.";
    countWords(inputStr);
    findLongestWord(inputStr);
    findMostFrequentWord(inputStr);
    return 0;
}