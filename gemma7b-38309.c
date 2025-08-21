//Gemma-7B DATASET v1.0 Category: Typing Speed Test ; Style: high level of detail
#include <stdio.h>
#include <time.h>

#define MAX_WORDS 100

int main()
{
    char word[MAX_WORDS][20];
    int i, j, k, time_start, time_end, total_time = 0, words_entered = 0;
    clock_t start, end;

    // Allocate memory for words
    for(i = 0; i < MAX_WORDS; i++)
    {
        word[i][0] = '\0';
    }

    // Start the timer
    start = clock();

    // Get the user input
    printf("Enter a word: ");
    scanf("%s", word[words_entered]);

    // Increment the number of words entered
    words_entered++;

    // Loop until the user enters a stop word
    while(strcmp(word[words_entered - 1], "stop") != 0)
    {
        printf("Enter a word: ");
        scanf("%s", word[words_entered]);

        // Increment the number of words entered
        words_entered++;
    }

    // End the timer
    end = clock();

    // Calculate the time taken
    time_start = start;
    time_end = end;
    total_time = time_end - time_start;

    // Print the results
    printf("Total time taken: %d seconds", total_time);
    printf("\nNumber of words entered: %d", words_entered - 1);
    printf("\nAverage time per word: %.2f milliseconds", (float)total_time / (words_entered - 1));

    return 0;
}