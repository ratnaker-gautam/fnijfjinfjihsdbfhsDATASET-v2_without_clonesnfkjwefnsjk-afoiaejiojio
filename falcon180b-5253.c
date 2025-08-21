//Falcon-180B DATASET v1.0 Category: String manipulation ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#define MAX_LENGTH 1000

typedef struct {
    int frequency;
    char letter;
} FrequencyPair;

int compareFrequency(const void *a, const void *b) {
    FrequencyPair *pairA = (FrequencyPair *)a;
    FrequencyPair *pairB = (FrequencyPair *)b;
    if (pairA->frequency > pairB->frequency) {
        return -1;
    } else if (pairA->frequency < pairB->frequency) {
        return 1;
    } else {
        return 0;
    }
}

int main() {
    char inputString[MAX_LENGTH];
    printf("Enter a string: ");
    fgets(inputString, MAX_LENGTH, stdin);
    inputString[strcspn(inputString, "\n")] = '\0'; // Remove newline character from input string

    // Convert input string to lowercase
    int length = strlen(inputString);
    for (int i = 0; i < length; i++) {
        inputString[i] = tolower(inputString[i]);
    }

    // Count frequency of each letter
    int letterFrequency[26] = {0};
    for (int i = 0; i < length; i++) {
        if (isalpha(inputString[i])) {
            letterFrequency[inputString[i] - 'a']++;
        }
    }

    // Sort letters by frequency
    FrequencyPair frequencyPairs[26];
    for (int i = 0; i < 26; i++) {
        if (letterFrequency[i] > 0) {
            frequencyPairs[i].frequency = letterFrequency[i];
            frequencyPairs[i].letter = i + 'a';
        }
    }
    qsort(frequencyPairs, 26, sizeof(FrequencyPair), compareFrequency);

    // Print frequency table
    printf("Frequency table:\n");
    for (int i = 0; i < 26; i++) {
        if (frequencyPairs[i].frequency > 0) {
            printf("%c: %d\n", frequencyPairs[i].letter, frequencyPairs[i].frequency);
        }
    }

    // Calculate average letter frequency
    double averageFrequency = 0;
    for (int i = 0; i < 26; i++) {
        if (frequencyPairs[i].frequency > 0) {
            averageFrequency += frequencyPairs[i].frequency;
        }
    }
    averageFrequency /= 26;
    printf("Average letter frequency: %.2f\n", averageFrequency);

    return 0;
}