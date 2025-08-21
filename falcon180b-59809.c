//Falcon-180B DATASET v1.0 Category: Image Classification system ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 100
#define MAX_WORD_LENGTH 20

struct Word {
    char word[MAX_WORD_LENGTH];
    int count;
};

int main() {
    char input[MAX_WORD_LENGTH];
    struct Word words[MAX_WORDS];
    int numWords = 0;
    int i;

    // Initialize all word counts to 0
    for (i = 0; i < MAX_WORDS; i++) {
        words[i].count = 0;
    }

    // Read input file
    FILE* inputFile = fopen("input.txt", "r");
    if (inputFile == NULL) {
        printf("Error: Could not open input file.\n");
        exit(1);
    }

    // Count occurrences of each word
    while (fscanf(inputFile, "%s", input)!= EOF) {
        input[strcspn(input, ",.?!;:\n")] = '\0'; // Remove punctuation
        i = 0;
        while (i < numWords && strcmp(words[i].word, input)!= 0) {
            i++;
        }
        if (i == numWords) {
            if (numWords == MAX_WORDS) {
                printf("Error: Maximum number of words reached.\n");
                exit(1);
            }
            strcpy(words[numWords].word, input);
            numWords++;
        }
        words[i].count++;
    }

    // Close input file
    fclose(inputFile);

    // Sort words by count
    for (i = 0; i < numWords - 1; i++) {
        for (int j = i + 1; j < numWords; j++) {
            if (words[j].count > words[i].count) {
                struct Word temp = words[i];
                words[i] = words[j];
                words[j] = temp;
            }
        }
    }

    // Output word count
    printf("Word Count:\n");
    for (i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    // Output word frequency
    printf("\nFrequency:\n");
    for (i = 0; i < numWords; i++) {
        printf("%s: %.2f%%\n", words[i].word, (float)words[i].count / (float)numWords * 100.0);
    }

    return 0;
}