//Gemma-7B DATASET v1.0 Category: Typing Speed Test ; Style: high level of detail
#include <stdio.h>
#include <time.h>

#define MAX_WORDS 100
#define WORDS_PER_LINE 20

int main()
{
    char words[MAX_WORDS][WORDS_PER_LINE];
    int i, j, score = 0, total_words = 0;
    time_t start, end;

    // Initialize words
    for (i = 0; i < MAX_WORDS; i++)
    {
        for (j = 0; j < WORDS_PER_LINE; j++)
        {
            words[i][j] = '\0';
        }
    }

    // Get user input
    printf("Enter words (separated by space):\n");
    scanf("%s", words[0]);

    // Split words and count total words
    char *p = strtok(words[0], " ");
    while (p)
    {
        total_words++;
        p = strtok(NULL, " ");
    }

    // Start timer
    start = time(NULL);

    // Type the words as fast as you can
    for (i = 0; i < total_words; i++)
    {
        printf("%s ", words[0][i]);
    }

    // Stop timer
    end = time(NULL);

    // Calculate time taken and score
    score = (int) (end - start) * total_words;

    // Display results
    printf("\nYour score: %d words per second\n", score);

    return 0;
}