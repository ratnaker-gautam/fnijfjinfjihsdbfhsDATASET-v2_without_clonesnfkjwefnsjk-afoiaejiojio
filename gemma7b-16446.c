//Gemma-7B DATASET v1.0 Category: Typing Speed Test ; Style: creative
#include <stdio.h>
#include <time.h>

#define MAX_WORDS 100
#define WORDS_PER_LINE 20

int main()
{
    char words[MAX_WORDS][WORDS_PER_LINE];
    int i, j, k, time_start, time_end, words_entered = 0;

    time_start = clock();

    // Allocate memory for the words
    for (i = 0; i < MAX_WORDS; i++)
    {
        for (j = 0; j < WORDS_PER_LINE; j++)
        {
            words[i][j] = '\0';
        }
    }

    // Start the timer
    time_start = clock();

    // Prompt the user to enter words
    printf("Enter words, one per line: \n");

    // Loop until the user has entered the maximum number of words
    while (words_entered < MAX_WORDS)
    {
        // Get the word from the user
        scanf("%s", words[words_entered][0]);

        // Increment the number of words entered
        words_entered++;
    }

    // Stop the timer
    time_end = clock();

    // Calculate the time taken
    int time_taken = time_end - time_start;

    // Print the results
    printf("You have entered a total of %d words in %d seconds.\n", words_entered, time_taken);
    printf("Your typing speed is %d words per second.\n", (words_entered * 1000) / time_taken);

    return 0;
}