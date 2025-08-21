//GPT-4o-mini DATASET v1.0 Category: Sentiment analysis tool ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SENTENCE_LENGTH 512
#define MAX_WORDS 100
#define MAX_WORD_LENGTH 20

// Function to convert string to lowercase
void to_lowercase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

// Function to split a sentence into words
int split_into_words(char *sentence, char words[MAX_WORDS][MAX_WORD_LENGTH]) {
    int count = 0;
    char *token = strtok(sentence, " ");
    while (token != NULL && count < MAX_WORDS) {
        strncpy(words[count], token, MAX_WORD_LENGTH - 1);
        words[count][MAX_WORD_LENGTH - 1] = '\0'; // Ensure null termination
        count++;
        token = strtok(NULL, " ");
    }
    return count;
}

// Count sentiment words and return score
int analyze_sentiment(char words[MAX_WORDS][MAX_WORD_LENGTH], int word_count) {
    // Sample sentiment words - in a real scenario, this would be a more exhaustive list
    const char *positive_words[] = {"happy", "joy", "love", "great", "excellent", "fantastic", "amazing", "wonderful", "good"};
    const char *negative_words[] = {"sad", "hate", "bad", "terrible", "awful", "worst", "disappointing"};
    
    int positive_count = 0;
    int negative_count = 0;

    for (int i = 0; i < word_count; i++) {
        for (int j = 0; j < sizeof(positive_words)/sizeof(positive_words[0]); j++) {
            if (strcmp(words[i], positive_words[j]) == 0) {
                positive_count++;
            }
        }
        for (int k = 0; k < sizeof(negative_words)/sizeof(negative_words[0]); k++) {
            if (strcmp(words[i], negative_words[k]) == 0) {
                negative_count++;
            }
        }
    }
    return positive_count - negative_count; // Returns positive or negative score
}

// Print sentiment analysis results
void print_sentiment_results(int score) {
    if (score > 0) {
        printf("The sentiment is predominantly positive! 🌟\n");
    } else if (score < 0) {
        printf("The sentiment is predominantly negative. 😞\n");
    } else {
        printf("The sentiment is neutral. 😐\n");
    }
}

int main() {
    char sentence[MAX_SENTENCE_LENGTH];
    
    printf("Welcome to the lively Sentiment Analysis Tool! 🎉\n");
    printf("Please enter a sentence for analysis (max %d characters):\n", MAX_SENTENCE_LENGTH - 1);

    // Get user input
    fgets(sentence, sizeof(sentence), stdin);
    sentence[strcspn(sentence, "\n")] = 0; // Remove trailing newline character
    
    to_lowercase(sentence); // Convert to lowercase
    char words[MAX_WORDS][MAX_WORD_LENGTH];
    
    // Splitting sentence into words
    int word_count = split_into_words(sentence, words);
    
    // Analyzing sentiment
    int sentiment_score = analyze_sentiment(words, word_count);
    
    // Print results
    print_sentiment_results(sentiment_score);

    // Happy exit!
    printf("Thank you for using the Sentiment Analysis Tool! Have a fabulous day! 🌈\n");
    
    return 0;
}