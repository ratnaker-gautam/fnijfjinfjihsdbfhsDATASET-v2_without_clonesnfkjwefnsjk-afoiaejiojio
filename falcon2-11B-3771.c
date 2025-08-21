//Falcon2-11B DATASET v1.0 Category: Sentiment analysis tool ; Style: recursive
#include <stdio.h>
#include <string.h>

// Function to check sentiment of a sentence
int checkSentiment(char *sentence) {
    // Base case: If the length of the sentence is 0, it is a positive sentiment
    if (strlen(sentence) == 0) {
        return 1;
    }
    
    // Recursive case: Split the sentence into words
    char *word = strtok(sentence, " ");
    
    // Check the sentiment of each word
    while (word!= NULL) {
        // Check if the word is positive
        if (strstr(word, "good") || strstr(word, "great") || strstr(word, "happy")) {
            return 1;
        }
        
        // Check if the word is negative
        if (strstr(word, "bad") || strstr(word, "sad") || strstr(word, "angry")) {
            return -1;
        }
        
        // Check if the word is neutral
        if (strstr(word, "neutral") || strstr(word, "indifferent")) {
            return 0;
        }
        
        // Move to the next word
        word = strtok(NULL, " ");
    }
    
    // If no positive or negative words found, the sentiment is neutral
    return 0;
}

int main() {
    // Example sentence
    char sentence[] = "I am feeling good today.";
    
    // Check sentiment of the sentence
    int sentiment = checkSentiment(sentence);
    
    // Print sentiment
    printf("Sentiment: %d\n", sentiment);
    
    return 0;
}