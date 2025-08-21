//Falcon-180B DATASET v1.0 Category: Browser Plugin ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define WORD_LENGTH 50

// Function to count the number of words in a string
int countWords(char* str) {
    int count = 0;
    char* word = strtok(str, " ");

    while (word!= NULL) {
        count++;
        word = strtok(NULL, " ");
    }

    return count;
}

// Function to display the most frequent words in a string
void displayFrequentWords(char* str, int freq[]) {
    int i, j;

    for (i = 0; i < MAX_WORDS; i++) {
        freq[i] = 0;
    }

    char* word = strtok(str, " ");

    while (word!= NULL) {
        int index = 0;
        while (index < MAX_WORDS && freq[index] > 0) {
            index++;
        }

        if (index < MAX_WORDS) {
            freq[index]++;
        }

        word = strtok(NULL, " ");
    }

    for (i = 0; i < MAX_WORDS; i++) {
        if (freq[i] > 0) {
            printf("%d. %s - %d\n", i + 1, strtok(str, " "), freq[i]);
        }
    }
}

int main() {
    char str[1000];

    printf("Enter a string: ");
    fgets(str, sizeof(str), stdin);

    int freq[MAX_WORDS] = { 0 };
    displayFrequentWords(str, freq);

    return 0;
}