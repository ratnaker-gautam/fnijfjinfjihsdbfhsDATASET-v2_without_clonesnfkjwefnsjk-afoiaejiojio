//Gemma-7B DATASET v1.0 Category: Typing Speed Test ; Style: portable
#include <stdio.h>
#include <time.h>

#define MAX_WORDS 100

char words[MAX_WORDS][20];

int main()
{
    int i, j, k, time_start, time_end, total_time = 0;
    char input_word[20];

    // Fill the words array with random words
    for (i = 0; i < MAX_WORDS; i++)
    {
        for (j = 0; j < 20; j++)
        {
            words[i][j] = rand() % 26 + 97;
        }
    }

    // Start the timer
    time_start = clock();

    // User types a word
    printf("Type a word: ");
    scanf("%s", input_word);

    // Check if the word is in the array
    for (k = 0; k < MAX_WORDS; k++)
    {
        if (strcmp(input_word, words[k]) == 0)
        {
            // End the timer
            time_end = clock();

            // Calculate the time taken
            int time_taken = time_end - time_start;

            // Add the time taken to the total time
            total_time += time_taken;

            // Print the word and its time taken
            printf("Word: %s, Time taken: %d milliseconds\n", words[k], time_taken);
        }
    }

    // Print the total time taken
    printf("Total time taken: %d milliseconds\n", total_time);

    return 0;
}