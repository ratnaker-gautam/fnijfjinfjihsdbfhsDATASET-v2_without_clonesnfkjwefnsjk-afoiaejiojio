//Gemma-7B DATASET v1.0 Category: Typing Speed Test ; Style: energetic
#include <stdio.h>
#include <time.h>

#define MAX_WORDS 100
#define WORDS_PER_LINE 20

int main()
{
    char words[MAX_WORDS][WORDS_PER_LINE];
    int i, j, k, score = 0, time_taken = 0;

    time_t start_time, end_time;

    // Fill the words array with random words
    for (i = 0; i < MAX_WORDS; i++)
    {
        for (j = 0; j < WORDS_PER_LINE; j++)
        {
            words[i][j] = 'a' + rand() % 26;
        }
    }

    // Start the timer
    start_time = time(NULL);

    // Prompt the user to type the words
    for (k = 0; k < MAX_WORDS; k++)
    {
        for (j = 0; j < WORDS_PER_LINE; j++)
        {
            printf("%c ", words[k][j]);
        }
        printf("\n");
    }

    // Stop the timer
    end_time = time(NULL);

    // Calculate the time taken
    time_taken = end_time - start_time;

    // Calculate the score
    score = (MAX_WORDS * WORDS_PER_LINE) - time_taken;

    // Display the results
    printf("Your score: %d\n", score);
    printf("Time taken: %d seconds\n", time_taken);

    return 0;
}