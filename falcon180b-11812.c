//Falcon-180B DATASET v1.0 Category: Typing Speed Test ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 100
#define MAX_WORD_LENGTH 20

typedef struct {
    char word[MAX_WORD_LENGTH];
    int length;
} Word;

int main() {
    srand(time(NULL));

    Word words[MAX_WORDS];
    int numWords = 0;

    FILE *dictionary = fopen("dictionary.txt", "r");
    if (dictionary == NULL) {
        printf("Error: Could not open dictionary file.\n");
        return 1;
    }

    char line[MAX_WORD_LENGTH];
    while (fgets(line, MAX_WORD_LENGTH, dictionary)!= NULL) {
        line[strcspn(line, "\n")] = '\0'; // Remove newline character
        if (strlen(line) > 0) {
            words[numWords].length = strlen(line);
            strcpy(words[numWords].word, line);
            numWords++;
        }
    }

    fclose(dictionary);

    int totalWords = numWords;
    int correctWords = 0;
    int incorrectWords = 0;

    int startTime = clock();

    char userInput[MAX_WORD_LENGTH];
    for (int i = 0; i < numWords; i++) {
        printf("Word %d: ", i+1);
        fgets(userInput, MAX_WORD_LENGTH, stdin);
        userInput[strcspn(userInput, "\n")] = '\0'; // Remove newline character

        if (strcmp(userInput, words[i].word) == 0) {
            correctWords++;
        } else {
            incorrectWords++;
        }
    }

    int endTime = clock();
    double elapsedTime = (double)(endTime - startTime) / CLOCKS_PER_SEC;

    printf("\nResults:\n");
    printf("Total words: %d\n", totalWords);
    printf("Correct words: %d\n", correctWords);
    printf("Incorrect words: %d\n", incorrectWords);
    printf("Accuracy: %.2f%%\n", (correctWords / totalWords) * 100);
    printf("WPM: %.2f\n", (double)totalWords / (elapsedTime * 60));

    return 0;
}