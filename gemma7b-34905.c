//Gemma-7B DATASET v1.0 Category: Typing Speed Test ; Style: Linus Torvalds
#include <stdio.h>
#include <time.h>

#define MAX_WORDS 1000

int main()
{
    char words[MAX_WORDS][256];
    int i, j, k, time_start, time_end, total_words = 0;
    char input[256];

    // Fill the words array with random text
    for (i = 0; i < MAX_WORDS; i++)
    {
        for (j = 0; j < 256; j++)
        {
            words[i][j] = (rand() % 26) + 'a';
        }
    }

    // Start the timer
    time_start = clock();

    // Get the user input
    printf("Type as fast as you can:\n");
    fgets(input, 256, stdin);

    // Count the number of words the user typed
    k = 0;
    for (i = 0; input[i] != '\0'; i++)
    {
        if (input[i] == ' ')
        {
            k++;
        }
    }

    // Stop the timer
    time_end = clock();

    // Calculate the time taken and number of words typed
    int time_taken = time_end - time_start;
    int words_typed = k;

    // Print the results
    printf("Number of words typed: %d\n", words_typed);
    printf("Time taken: %d milliseconds\n", time_taken);
    printf("Your typing speed: %d words per second\n", words_typed * 1000 / time_taken);

    return 0;
}