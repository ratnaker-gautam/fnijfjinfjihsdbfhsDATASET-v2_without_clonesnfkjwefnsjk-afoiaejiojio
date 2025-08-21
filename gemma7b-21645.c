//Gemma-7B DATASET v1.0 Category: Typing Speed Test ; Style: expert-level
#include <stdio.h>
#include <time.h>

#define MAX_WORDS 100
#define WORDS_PER_LINE 10

int main()
{
    char words[MAX_WORDS][WORDS_PER_LINE];
    int i, j, k, score = 0, time_taken = 0;
    clock_t start, end;

    // Generate random words
    for (i = 0; i < MAX_WORDS; i++)
    {
        for (j = 0; j < WORDS_PER_LINE; j++)
        {
            words[i][j] = rand() % 26 + 'a';
        }
    }

    // Start the timer
    start = clock();

    // Prompt the user to type the words
    for (k = 0; k < MAX_WORDS; k++)
    {
        for (j = 0; j < WORDS_PER_LINE; j++)
        {
            printf("%c ", words[k][j]);
        }
        printf("\n");
        gets(words[k]);
    }

    // Stop the timer
    end = clock();

    // Calculate the time taken
    time_taken = (end - start) / CLOCKS_PER_SEC;

    // Calculate the score
    score = (MAX_WORDS * WORDS_PER_LINE) - time_taken;

    // Print the results
    printf("Your score: %d", score);
    printf("\nTime taken: %d seconds", time_taken);

    return 0;
}