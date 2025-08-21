//GEMINI-pro DATASET v1.0 Category: Typing Speed Test ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 20

typedef struct {
    char word[MAX_WORD_LENGTH];
    int length;
} Word;

int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Generate a list of words
    Word words[MAX_WORDS];
    for (int i = 0; i < MAX_WORDS; i++) {
        // Generate a random word length
        int length = rand() % MAX_WORD_LENGTH + 1;

        // Generate a random word
        for (int j = 0; j < length; j++) {
            words[i].word[j] = 'a' + rand() % 26;
        }

        // Set the word's length
        words[i].length = length;
    }

    // Get the user's input
    char input[MAX_WORD_LENGTH];
    printf("Type the following words as fast as you can:\n");
    for (int i = 0; i < MAX_WORDS; i++) {
        printf("%s ", words[i].word);
    }
    printf("\n");
    scanf("%s", input);

    // Calculate the user's typing speed
    int correct = 0;
    int total = 0;
    for (int i = 0; i < MAX_WORDS; i++) {
        if (strcmp(input, words[i].word) == 0) {
            correct++;
        }
        total++;
    }

    float speed = (float)correct / total * 60;

    // Print the user's typing speed
    printf("Your typing speed is %.2f words per minute.\n", speed);

    return 0;
}