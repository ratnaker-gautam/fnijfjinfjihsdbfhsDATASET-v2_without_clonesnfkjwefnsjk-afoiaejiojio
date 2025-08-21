//Gemma-7B DATASET v1.0 Category: Typing Speed Test ; Style: rigorous
#include <stdio.h>
#include <time.h>
#include <stdlib.h>

#define MAX_WORDS 10

typedef struct Word {
    char *word;
    int frequency;
} Word;

Word words[MAX_WORDS];

void insertWord(char *word) {
    int i = 0;
    for (i = 0; i < MAX_WORDS; i++) {
        if (words[i].word == NULL) {
            words[i].word = strdup(word);
            words[i].frequency = 1;
            return;
        } else if (strcmp(words[i].word, word) == 0) {
            words[i].frequency++;
            return;
        }
    }

    // If no free slot, allocate a new word
    words[MAX_WORDS - 1].word = strdup(word);
    words[MAX_WORDS - 1].frequency = 1;
}

int main() {
    char input[255];
    int i = 0;
    clock_t start, end;
    double timeTaken;

    // Insert some sample words
    insertWord("Hello");
    insertWord("World");
    insertWord("Welcome");

    // Start the timer
    start = clock();

    // Prompt the user to type a word
    printf("Type a word: ");
    scanf("%s", input);

    // Insert the user's word
    insertWord(input);

    // Stop the timer
    end = clock();

    // Calculate the time taken
    timeTaken = (double)(end - start) / CLOCKS_PER_SEC;

    // Print the results
    printf("Word: %s\n", words[i].word);
    printf("Frequency: %d\n", words[i].frequency);
    printf("Time taken: %.2f seconds\n", timeTaken);

    return 0;
}