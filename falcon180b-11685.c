//Falcon-180B DATASET v1.0 Category: Typing Speed Test ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_WORDS 100
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int length;
} Word;

int main() {
    srand(time(NULL));
    Word words[MAX_WORDS];
    int num_words;
    int i;

    // Generate random words
    for (i = 0; i < MAX_WORDS; i++) {
        int length = rand() % 5 + 5;
        char word[MAX_WORD_LENGTH];
        sprintf(word, "word%d", i);
        strncpy(words[i].word, word, length);
        words[i].length = length;
    }

    // Print instructions
    printf("Welcome to the Typing Speed Test!\n");
    printf("You will be typing %d words.\n", MAX_WORDS);
    printf("Press ENTER to begin.\n");
    getchar();

    // Start timer
    clock_t start_time = clock();

    // Get user input
    for (i = 0; i < MAX_WORDS; i++) {
        printf("Type the word: ");
        scanf("%s", words[i].word);

        // Check if input is correct
        if (strcmp(words[i].word, words[i].word + words[i].length)!= 0) {
            printf("Incorrect!\n");
        } else {
            printf("Correct!\n");
        }
    }

    // Stop timer
    clock_t end_time = clock();
    double elapsed_time = (double)(end_time - start_time) / CLOCKS_PER_SEC;

    // Print results
    printf("\nYou typed %d words in %.2f seconds.\n", MAX_WORDS, elapsed_time);
    printf("Your typing speed is %.2f words per second.\n", MAX_WORDS / elapsed_time);

    return 0;
}