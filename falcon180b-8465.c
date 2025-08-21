//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define WORD_LENGTH_MAX 50

// Function to count the frequency of each word
void countWords(char* text) {
    int wordCounts[MAX_WORDS] = {0};
    char words[MAX_WORDS][WORD_LENGTH_MAX];
    int numWords = 0;

    char* word = strtok(text, ",.?!;:");

    while (word!= NULL) {
        if (numWords >= MAX_WORDS) {
            printf("Error: Too many words!\n");
            exit(1);
        }

        strcpy(words[numWords], word);
        wordCounts[numWords]++;
        numWords++;

        word = strtok(NULL, ",.?!;:");
    }

    // Print the frequency of each word
    printf("Word\tFrequency\n");
    for (int i = 0; i < numWords; i++) {
        printf("%s\t%d\n", words[i], wordCounts[i]);
    }
}

int main() {
    char text[10000];

    // Read in the text from a file
    FILE* file = fopen("text.txt", "r");
    if (file == NULL) {
        printf("Error: Could not open file!\n");
        exit(1);
    }

    fgets(text, 10000, file);
    fclose(file);

    // Count the frequency of each word
    countWords(text);

    return 0;
}