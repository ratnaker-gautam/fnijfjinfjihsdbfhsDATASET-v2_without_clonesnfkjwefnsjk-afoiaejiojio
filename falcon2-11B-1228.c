//Falcon2-11B DATASET v1.0 Category: Sentiment analysis tool ; Style: optimized
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Define a function to perform sentiment analysis on a given text
void sentiment_analysis(const char* text) {
    // Get the length of the text
    int len = strlen(text);
    
    // Initialize a variable to store the sentiment score
    int sentiment = 0;
    
    // Iterate over each character in the text
    for (int i = 0; i < len; i++) {
        // Check if the character is a positive sentiment word
        if (strcmp(text + i, "happy") == 0 || strcmp(text + i, "joy") == 0 ||
            strcmp(text + i, "excited") == 0 || strcmp(text + i, "love") == 0 ||
            strcmp(text + i, "great") == 0 || strcmp(text + i, "amazing") == 0 ||
            strcmp(text + i, "awesome") == 0 || strcmp(text + i, "wonderful") == 0 ||
            strcmp(text + i, "good") == 0 || strcmp(text + i, "fantastic") == 0 ||
            strcmp(text + i, "perfect") == 0 || strcmp(text + i, "perfection") == 0) {
            sentiment++;
        }
        
        // Check if the character is a negative sentiment word
        else if (strcmp(text + i, "sad") == 0 || strcmp(text + i, "depressed") == 0 ||
            strcmp(text + i, "unhappy") == 0 || strcmp(text + i, "angry") == 0 ||
            strcmp(text + i, "hate") == 0 || strcmp(text + i, "terrible") == 0 ||
            strcmp(text + i, "disaster") == 0 || strcmp(text + i, "awful") == 0 ||
            strcmp(text + i, "bad") == 0 || strcmp(text + i, "horrible") == 0 ||
            strcmp(text + i, "disappointing") == 0 || strcmp(text + i, "disgusting") == 0 ||
            strcmp(text + i, "terrible") == 0 || strcmp(text + i, "disappointment") == 0 ||
            strcmp(text + i, "disgusting") == 0 || strcmp(text + i, "frustrating") == 0) {
            sentiment--;
        }
    }
    
    // Print the sentiment score
    printf("Sentiment score: %d\n", sentiment);
}

int main() {
    // Prompt the user to enter some text
    printf("Enter some text: ");
    char text[100];
    fgets(text, sizeof(text), stdin);
    
    // Remove the newline character from the input
    text[strcspn(text, "\n")] = '\0';
    
    // Perform sentiment analysis on the text
    sentiment_analysis(text);
    
    return 0;
}