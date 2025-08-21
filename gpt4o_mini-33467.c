//GPT-4o-mini DATASET v1.0 Category: Sentiment analysis tool ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SENTENCE_LENGTH 1000
#define MAX_WORD_LENGTH 100
#define MAX_WORDS 200

// Function to read a sentence from the user
void read_sentence(char *sentence) {
    printf("Enter a sentence for sentiment analysis: ");
    fgets(sentence, MAX_SENTENCE_LENGTH, stdin);
    // Removing newline character from the end of the sentence
    size_t len = strlen(sentence);
    if (len > 0 && sentence[len - 1] == '\n') {
        sentence[len - 1] = '\0';
    }
}

// Function to split the sentence into words
int split_sentence_into_words(char *sentence, char words[MAX_WORDS][MAX_WORD_LENGTH]) {
    int count = 0;
    char *token = strtok(sentence, " ");
    
    while (token != NULL && count < MAX_WORDS) {
        strncpy(words[count], token, MAX_WORD_LENGTH);
        words[count][MAX_WORD_LENGTH - 1] = '\0'; // Ensure null termination
        count++;
        token = strtok(NULL, " ");
    }
    
    return count;
}

// Function to analyze sentiment based on predefined positive and negative words
const char* analyze_sentiment(char words[MAX_WORDS][MAX_WORD_LENGTH], int word_count) {
    const char *positive_words[] = {"good", "great", "happy", "joy", "love", "excellent", "fantastic", "amazing"};
    const char *negative_words[] = {"bad", "sad", "angry", "hate", "terrible", "awful", "horrible", "disgusting"};
    
    int positive_count = 0;
    int negative_count = 0;

    for (int i = 0; i < word_count; i++) {
        for (int j = 0; j < sizeof(positive_words) / sizeof(positive_words[0]); j++) {
            if (strcasecmp(words[i], positive_words[j]) == 0) {
                positive_count++;
            }
        }
        for (int k = 0; k < sizeof(negative_words) / sizeof(negative_words[0]); k++) {
            if (strcasecmp(words[i], negative_words[k]) == 0) {
                negative_count++;
            }
        }
    }

    if (positive_count > negative_count) {
        return "Positive Sentiment";
    } else if (negative_count > positive_count) {
        return "Negative Sentiment";
    } else {
        return "Neutral Sentiment";
    }
}

// Main function to coordinate sentiment analysis
int main() {
    char sentence[MAX_SENTENCE_LENGTH];
    char words[MAX_WORDS][MAX_WORD_LENGTH];

    // Step 1: Read sentence
    read_sentence(sentence);

    // Step 2: Split the sentence into words
    int word_count = split_sentence_into_words(sentence, words);
    
    // Step 3: Analyze sentiment
    const char *result = analyze_sentiment(words, word_count);

    // Step 4: Print the analysis result
    printf("Sentiment Analysis Result: %s\n", result);

    return 0;
}