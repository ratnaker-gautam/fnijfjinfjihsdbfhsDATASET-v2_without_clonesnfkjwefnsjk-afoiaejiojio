//MISTRAL-7B DATASET v1.0 Category: Sentiment analysis tool ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 100
#define WORD_LENGTH 20

// Predefined lists of positive and negative words
char *positiveWords[MAX_WORDS] = {
    "amazing", "awesome", "fantastic", "great", "happy",
    "joyful", "marvelous", "nice", "positive", "pleased",
    "pleasing", "proud", "satisfied", "terrific", "thrilled",
    "wonderful"
};

char *negativeWords[MAX_WORDS] = {
    "awful", "bad", "disappointing", "disgusting", "distressing",
    "frustrating", "hateful", "horrible", "miserable", "negative",
    "pessimistic", "regretful", "sad", "sorrowful", "terrible",
    "unhappy"
};

int main() {
    char input[100];
    char words[MAX_WORDS][WORD_LENGTH];
    int numWords = 0, sentimentScore = 0;
    int i, j;

    printf("Welcome to the Sentiment Analyzer! Enter a sentence:\n");
    fgets(input, sizeof(input), stdin);
    input[strcspn(input, "\n")] = '\0'; // Remove newline character

    // Tokenize the input sentence into words
    sscanf(input, " %s%*s", words[numWords++]);
    for (i = 1; i < 100 && isalpha(input[i]); i++) {
        if (isspace(input[i])) {
            sscanf(input + i, " %s", words[numWords++]);
            i += strlen(words[numWords - 1]) - 1;
        }
    }

    // Calculate sentiment score by checking for positive and negative words
    for (i = 0; i < numWords; i++) {
        for (j = 0; j < MAX_WORDS; j++) {
            if (strcmp(words[i], positiveWords[j]) == 0) {
                sentimentScore += 1;
                break;
            } else if (strcmp(words[i], negativeWords[j]) == 0) {
                sentimentScore -= 1;
                break;
            }
        }
    }

    // Determine sentiment based on sentiment score
    if (sentimentScore > 0)
        printf("The sentiment of your sentence is: Positive\n");
    else if (sentimentScore < 0)
        printf("The sentiment of your sentence is: Negative\n");
    else
        printf("The sentiment of your sentence is: Neutral\n");

    return 0;
}