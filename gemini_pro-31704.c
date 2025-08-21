//GEMINI-pro DATASET v1.0 Category: Sentiment analysis tool ; Style: invasive
#include <stdio.h>
#include <string.h>

#define MAX_SENTIMENT_SCORE 100
#define MIN_SENTIMENT_SCORE -100

// Initialize the sentiment lexicon.
const char *positiveWords[] = {
    "good", "great", "excellent", "awesome", "superb",
    "fantastic", "marvelous", "wonderful", "terrific", "splendid",
    "glorious", "magnificent", "beautiful", "lovely", "nice",
    "sweet", "kind", "friendly", "helpful", "generous"
};
const int numPositiveWords = sizeof(positiveWords) / sizeof(char *);

const char *negativeWords[] = {
    "bad", "terrible", "horrible", "awful", "dreadful",
    "miserable", "wretched", "pathetic", "pitiful", "awful",
    "terrible", "horrible", "ugly", "nasty", "mean",
    "cruel", "ruthless", "evil", "wicked", "sinful"
};
const int numNegativeWords = sizeof(negativeWords) / sizeof(char *);

// Calculate the sentiment score of a given string.
int calculateSentimentScore(const char *str) {
    int score = 0;

    char *word = strtok(str, " ");
    while (word != NULL) {
        int i;
        for (i = 0; i < numPositiveWords; i++) {
            if (strcmp(word, positiveWords[i]) == 0) {
                score += 1;
                break;
            }
        }
        for (i = 0; i < numNegativeWords; i++) {
            if (strcmp(word, negativeWords[i]) == 0) {
                score -= 1;
                break;
            }
        }

        word = strtok(NULL, " ");
    }

    return score;
}

// Print the sentiment score of a given string.
void printSentimentScore(const char *str) {
    int score = calculateSentimentScore(str);

    if (score > 0) {
        printf("The sentiment score of '%s' is %d (positive).\n", str, score);
    } else if (score < 0) {
        printf("The sentiment score of '%s' is %d (negative).\n", str, score);
    } else {
        printf("The sentiment score of '%s' is 0 (neutral).\n", str);
    }
}

// Get a string from the user.
char *getInputString() {
    char *str = NULL;
    size_t len = 0;
    getline(&str, &len, stdin);
    return str;
}

// Main function.
int main() {
    char *str = getInputString();
    printSentimentScore(str);
    return 0;
}