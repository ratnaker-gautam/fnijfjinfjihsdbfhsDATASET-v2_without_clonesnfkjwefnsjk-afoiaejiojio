//Gemma-7B DATASET v1.0 Category: Typing Speed Test ; Style: cheerful
#include <stdio.h>
#include <time.h>

#define MAX_WORDS 100
#define WORDS_PER_LINE 20

int main()
{
    char words[MAX_WORDS][WORDS_PER_LINE];
    int i, j, k, time_start, time_end, total_time = 0;
    clock_t start_clock, end_clock;

    // Generate random words
    for (i = 0; i < MAX_WORDS; i++)
    {
        for (j = 0; j < WORDS_PER_LINE; j++)
        {
            words[i][j] = 'a' + rand() % 26;
        }
    }

    // Start the timer
    start_clock = clock();
    time_start = time(NULL);

    // Prompt the user to type the words
    printf("Start typing the following words as quickly as possible:\n");
    for (k = 0; k < MAX_WORDS; k++)
    {
        for (j = 0; j < WORDS_PER_LINE; j++)
        {
            printf("%c ", words[k][j]);
        }
        printf("\n");
    }

    // Stop the timer
    end_clock = clock();
    time_end = time(NULL);

    // Calculate the time taken
    total_time = (time_end - time_start) * CLOCKS_PER_SEC + end_clock - start_clock;

    // Print the results
    printf("Congratulations! You completed the typing speed test.\n");
    printf("Your total time was: %d seconds.\n", total_time);
    printf("Your average words per second was: %d.\n", total_time / MAX_WORDS);

    return 0;
}