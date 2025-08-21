//Falcon2-11B DATASET v1.0 Category: Sentiment analysis tool ; Style: thoughtful
#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include <math.h>
#include <stdlib.h>

// Define the sentiment analysis functions
int isPositive(char *sentence) {
    int i;
    for (i = 0; sentence[i]!= '\0'; i++) {
        if (isupper(sentence[i]) || sentence[i] == '!') {
            return 0;
        }
    }
    return 1;
}

int isNegative(char *sentence) {
    int i;
    for (i = 0; sentence[i]!= '\0'; i++) {
        if (isupper(sentence[i]) || sentence[i] == '?') {
            return 0;
        }
    }
    return 1;
}

int isNeutral(char *sentence) {
    int i;
    for (i = 0; sentence[i]!= '\0'; i++) {
        if (isupper(sentence[i]) || sentence[i] == '.') {
            return 0;
        }
    }
    return 1;
}

int main() {
    // Prompt user for input
    printf("Enter a sentence: ");
    char sentence[100];
    fgets(sentence, 100, stdin);

    // Remove trailing newline
    sentence[strcspn(sentence, "\n")] = '\0';

    // Analyze the sentiment
    int sentiment = isPositive(sentence)? 1 : isNegative(sentence)? -1 : 0;

    printf("Sentiment: %d\n", sentiment);

    return 0;
}