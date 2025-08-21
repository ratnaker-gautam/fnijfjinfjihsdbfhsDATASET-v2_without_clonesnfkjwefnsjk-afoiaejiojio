//Gemma-7B DATASET v1.0 Category: Data mining ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX 100

void main()
{

    // Data Mining Example - Sentiment Analysis

    // Define an array of strings to store reviews
    char **reviews = (char **)malloc(MAX * sizeof(char *));

    // Get the reviews from the user
    printf("Enter a review: ");
    reviews[0] = (char *)malloc(100 * sizeof(char));
    fgets(reviews[0], 100, stdin);

    // Analyze the sentiment of the review
    int sentiment = analyzeSentiment(reviews[0]);

    // Print the sentiment of the review
    if (sentiment == 0)
    {
        printf("The review is neutral.\n");
    }
    else if (sentiment == 1)
    {
        printf("The review is positive.\n");
    }
    else
    {
        printf("The review is negative.\n");
    }

    // Free the memory allocated for the reviews
    for (int i = 0; i < MAX; i++)
    {
        if (reviews[i] != NULL)
        {
            free(reviews[i]);
        }
    }

    free(reviews);

    return 0;
}

int analyzeSentiment(char *review)
{

    // Count the number of positive and negative words in the review
    int positiveWords = countPositiveWords(review);
    int negativeWords = countNegativeWords(review);

    // If the number of positive words is greater than the number of negative words, the review is positive
    if (positiveWords > negativeWords)
    {
        return 1;
    }
    // If the number of negative words is greater than the number of positive words, the review is negative
    else if (negativeWords > positiveWords)
    {
        return -1;
    }
    // Otherwise, the review is neutral
    else
    {
        return 0;
    }
}

int countPositiveWords(char *review)
{

    // Create an array of positive words
    char *positiveWords[] = {"good", "excellent", "great", "wonderful", "fantastic", "amazing"};

    // Iterate over the review and count the number of positive words
    int count = 0;
    for (int i = 0; i < 6; i++)
    {
        if (strstr(review, positiveWords[i]) != NULL)
        {
            count++;
        }
    }

    return count;
}

int countNegativeWords(char *review)
{

    // Create an array of negative words
    char *negativeWords[] = {"bad", "poor", "terrible", "awful", "atrocious", "horrible"};

    // Iterate over the review and count the number of negative words
    int count = 0;
    for (int i = 0; i < 6; i++)
    {
        if (strstr(review, negativeWords[i]) != NULL)
        {
            count++;
        }
    }

    return count;
}