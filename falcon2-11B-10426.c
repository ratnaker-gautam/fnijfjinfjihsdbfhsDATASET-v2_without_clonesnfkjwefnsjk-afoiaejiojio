//Falcon2-11B DATASET v1.0 Category: Sentiment analysis tool ; Style: recursive
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_LEN 100

bool is_positive_word(char *word) {
    // Check if the word is a positive word (e.g., happy, great)
    if (strlen(word) > 3 &&!strncasecmp(word, "happy", 4)) {
        return true;
    }
    return false;
}

bool is_negative_word(char *word) {
    // Check if the word is a negative word (e.g., sad, terrible)
    if (strlen(word) > 3 &&!strncasecmp(word, "sad", 3)) {
        return true;
    }
    return false;
}

char* get_sentiment(char *str) {
    if (strlen(str) == 0) {
        return "neutral";
    }
    char *sentiment = (char*) malloc(MAX_LEN * sizeof(char));
    int i = 0;
    while (str[i]!= '\0') {
        char *word = strtok(str + i, " \n\t");
        if (is_positive_word(word)) {
            sentiment[i] = 'p';
            i++;
        } else if (is_negative_word(word)) {
            sentiment[i] = 'n';
            i++;
        } else {
            sentiment[i] = 'n';
            i++;
        }
        sentiment[i] = '\0';
    }
    return sentiment;
}

int main() {
    char *str = "This is a great day, but I feel sad about the terrible weather.";
    char *sentiment = get_sentiment(str);
    printf("Sentiment: %s\n", sentiment);
    free(sentiment);
    return 0;
}