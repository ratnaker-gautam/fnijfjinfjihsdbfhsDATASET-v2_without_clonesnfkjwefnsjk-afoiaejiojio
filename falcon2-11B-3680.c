//Falcon2-11B DATASET v1.0 Category: Sentiment analysis tool ; Style: post-apocalyptic
#include <stdio.h>
#include <string.h>

// Function to check if a sentence is positive, negative or neutral
int checkSentiment(char* sentence) {
    int count = 0;
    int positive = 0, negative = 0, neutral = 0;

    // Count the occurrences of each sentiment word
    for (int i = 0; i < strlen(sentence); i++) {
        if (sentence[i] == '+') {
            count++;
            positive++;
        } else if (sentence[i] == '-') {
            count++;
            negative++;
        } else if (sentence[i] == '.' || sentence[i] == '!' || sentence[i] == '?') {
            neutral++;
        }
    }

    // Compare the counts to determine the sentiment
    if (count > positive && count > negative) {
        return -1; // Neutral
    } else if (count > negative) {
        return 1; // Positive
    } else if (count > positive) {
        return 0; // Negative
    } else {
        return -1; // Neutral
    }
}

int main() {
    // Prompt the user to enter a sentence
    char sentence[100];
    printf("Enter a sentence: ");
    fgets(sentence, sizeof(sentence), stdin);

    // Remove the newline character
    sentence[strcspn(sentence, "\n")] = '\0';

    // Check the sentiment of the sentence
    int sentiment = checkSentiment(sentence);

    // Print the sentiment result
    if (sentiment == -1) {
        printf("The sentence is neutral.\n");
    } else if (sentiment == 1) {
        printf("The sentence is positive.\n");
    } else if (sentiment == 0) {
        printf("The sentence is negative.\n");
    } else {
        printf("Invalid input.\n");
    }

    return 0;
}