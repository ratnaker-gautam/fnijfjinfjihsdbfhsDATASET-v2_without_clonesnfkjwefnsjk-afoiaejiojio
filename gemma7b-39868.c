//Gemma-7B DATASET v1.0 Category: Typing Speed Test ; Style: systematic
#include <stdio.h>
#include <time.h>

#define MAX_WORDS 100

int main()
{
    char words[MAX_WORDS][20];
    int i, j, k, time_start, time_end, total_time = 0;
    char input[20];

    // Fill the words array with random words
    for (i = 0; i < MAX_WORDS; i++)
    {
        for (j = 0; j < 20; j++)
        {
            words[i][j] = (rand() % 26) + 'a';
        }
    }

    // Start the timer
    time_start = clock();

    // Get the user input
    printf("Type a word: ");
    scanf("%s", input);

    // Check if the user's word is in the words array
    for (k = 0; k < MAX_WORDS; k++)
    {
        if (strcmp(input, words[k]) == 0)
        {
            // Stop the timer
            time_end = clock();

            // Calculate the time taken
            int time_taken = time_end - time_start;

            // Add the time taken to the total time
            total_time += time_taken;

            // Print the time taken
            printf("Time taken: %d milliseconds\n", time_taken);
        }
    }

    // Print the total time taken
    printf("Total time taken: %d milliseconds\n", total_time);

    return 0;
}