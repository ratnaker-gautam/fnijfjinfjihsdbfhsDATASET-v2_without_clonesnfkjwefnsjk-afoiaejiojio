//Falcon-180B DATASET v1.0 Category: Sentiment analysis tool ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

// Function to clean the input string
void clean_string(char* input) {
    int i, j;
    for (i = 0, j = 0; input[i]; i++) {
        if (isalnum(input[i])) {
            input[j++] = tolower(input[i]);
        }
    }
    input[j] = '\0';
}

// Function to analyze the sentiment of the input string
int analyze_sentiment(char* input) {
    int positive_words = 0;
    int negative_words = 0;
    char* words = strtok(input, " ");
    while (words!= NULL) {
        if (strstr(words, "happy")!= NULL) {
            positive_words++;
        } else if (strstr(words, "sad")!= NULL) {
            negative_words++;
        }
        words = strtok(NULL, " ");
    }
    if (positive_words > negative_words) {
        return 1; // Positive sentiment
    } else if (negative_words > positive_words) {
        return -1; // Negative sentiment
    } else {
        return 0; // Neutral sentiment
    }
}

int main() {
    char input[1000];
    printf("Enter a sentence: ");
    fgets(input, sizeof(input), stdin);
    clean_string(input);
    int sentiment = analyze_sentiment(input);
    if (sentiment == 1) {
        printf("The sentiment is positive.\n");
    } else if (sentiment == -1) {
        printf("The sentiment is negative.\n");
    } else {
        printf("The sentiment is neutral.\n");
    }
    return 0;
}