//Falcon-180B DATASET v1.0 Category: Browser Plugin ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 30

// Function to count the frequency of each word in the input string
void countWords(char* input, int* wordFreq) {
    char* currWord = strtok(input, ",.?!;:");
    while (currWord!= NULL) {
        int i = 0;
        while (i < MAX_WORD_LENGTH && currWord[i]!= '\0') {
            currWord[i] = tolower(currWord[i]);
            i++;
        }
        currWord[i] = '\0';
        int wordIndex = hash(currWord);
        wordFreq[wordIndex]++;
        currWord = strtok(NULL, ",.?!;:");
    }
}

// Function to hash the input word to an index in the word frequency array
int hash(char* word) {
    int sum = 0;
    int i = 0;
    while (word[i]!= '\0') {
        sum += word[i];
        i++;
    }
    return sum % 100;
}

// Main function to take user input and display the word frequency
int main() {
    char input[1000];
    int wordFreq[100] = {0};
    printf("Enter a string: ");
    fgets(input, 1000, stdin);
    input[strcspn(input, "\n")] = '\0'; // Remove newline character from input
    countWords(input, wordFreq);
    printf("Word frequency:\n");
    for (int i = 0; i < 100; i++) {
        if (wordFreq[i] > 0) {
            printf("%d: %s\n", wordFreq[i], i < 26? "a" : i < 52? "b" : i < 78? "c" : "d");
        }
    }
    return 0;
}