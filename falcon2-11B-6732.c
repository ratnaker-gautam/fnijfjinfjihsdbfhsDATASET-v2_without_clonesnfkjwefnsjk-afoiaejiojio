//Falcon2-11B DATASET v1.0 Category: Data mining ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to count the frequency of words in a given text
int countWords(const char* text) {
    int frequency[26] = {0};
    char c;

    // Loop through the text and count the frequency of each word
    for (int i = 0; i < strlen(text); i++) {
        c = text[i];
        if (isalpha(c)) {
            frequency[c - 'a']++;
        }
    }

    return frequency[0];
}

// Function to find the most frequent word in a given text
int findMostFrequentWord(const char* text) {
    // Count the frequency of each word
    int frequency[26] = {0};
    char c;

    for (int i = 0; i < strlen(text); i++) {
        c = text[i];
        if (isalpha(c)) {
            frequency[c - 'a']++;
        }
    }

    // Find the most frequent word
    int maxFrequency = 0;
    char* mostFrequentWord = "";

    for (int i = 0; i < 26; i++) {
        if (frequency[i] > maxFrequency) {
            maxFrequency = frequency[i];
            mostFrequentWord = (char*)malloc(1 + maxFrequency);
            strcpy(mostFrequentWord, "");
        }
        else if (frequency[i] == maxFrequency) {
            strcat(mostFrequentWord, (char*)malloc(1 + frequency[i]));
            strcat(mostFrequentWord, " ");
        }
    }

    return strlen(mostFrequentWord);
}

int main() {
    const char* text = "This is a test. This is only a test.";
    int maxFrequency = countWords(text);
    printf("The most frequent word is: %s\n", findMostFrequentWord(text));
    return 0;
}