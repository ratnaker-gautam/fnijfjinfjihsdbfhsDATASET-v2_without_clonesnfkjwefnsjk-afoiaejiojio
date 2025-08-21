//GPT-4o-mini DATASET v1.0 Category: Sentiment analysis tool ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 256
#define MAX_WORDS 100
#define POSITIVE_WORDS 10
#define NEGATIVE_WORDS 10

// Lists of positive and negative words
const char *positive_words[POSITIVE_WORDS] = {
    "happy", "good", "great", "fantastic", "love", 
    "excellent", "wonderful", "amazing", "joy", "awesome"
};

const char *negative_words[NEGATIVE_WORDS] = {
    "sad", "bad", "terrible", "horrible", "hate", 
    "awful", "poor", "worst", "disappoint", "angry"
};

// Function to count sentiment in a sentence
int analyze_sentiment(const char *sentence) {
    int positive_count = 0;
    int negative_count = 0;
    
    // Tokenize the sentence into words
    char temp_sentence[MAX_LINE_LENGTH];
    strcpy(temp_sentence, sentence);
    
    char *word = strtok(temp_sentence, " ");
    while (word != NULL) {
        for (int i = 0; i < POSITIVE_WORDS; i++) {
            if (strcmp(word, positive_words[i]) == 0) {
                positive_count++;
            }
        }
        for (int j = 0; j < NEGATIVE_WORDS; j++) {
            if (strcmp(word, negative_words[j]) == 0) {
                negative_count++;
            }
        }
        word = strtok(NULL, " ");
    }
    
    return positive_count - negative_count; // Return the sentiment score
}

// Function to interpret sentiment score
void interpret_sentiment(int score) {
    if (score > 0) {
        printf("The sentence is positive!\n");
    } else if (score < 0) {
        printf("The sentence is negative!\n");
    } else {
        printf("The sentence is neutral.\n");
    }
}

// Main function
int main() {
    char input_line[MAX_LINE_LENGTH];
    
    printf("Welcome to the Retro Sentiment Analysis Tool!\n");
    printf("Type a sentence below for analysis (Type 'exit' to quit):\n");
    
    while (1) {
        printf("> ");
        fgets(input_line, sizeof(input_line), stdin);
        
        // Remove newline character from string
        input_line[strcspn(input_line, "\n")] = 0;
        
        // Check for exit command
        if (strcmp(input_line, "exit") == 0) {
            printf("Exiting the Sentiment Analysis Tool. Goodbye!\n");
            break;
        }
        
        // Analyze sentiment
        int sentiment_score = analyze_sentiment(input_line);
        printf("Sentiment Score: %d\n", sentiment_score);
        interpret_sentiment(sentiment_score);
    }
    
    return 0;
}