//GPT-4o-mini DATASET v1.0 Category: Sentiment analysis tool ; Style: inquisitive
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_SENTIMENT_WORDS 10
#define MAX_INPUT_LENGTH 256

// Function to convert a string to lowercase
void to_lowercase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

// Function to check the sentiment of a sentence
const char* analyze_sentiment(const char *sentence, const char *positive_words[], const char *negative_words[], int positive_count, int negative_count) {
    int positive_score = 0;
    int negative_score = 0;
    char temp_sentence[MAX_INPUT_LENGTH];

    // Copy the sentence to avoid modifying the original
    strncpy(temp_sentence, sentence, MAX_INPUT_LENGTH);
    temp_sentence[MAX_INPUT_LENGTH - 1] = '\0'; // Ensure null-termination

    // Tokenize the sentence and check for keywords
    char *word = strtok(temp_sentence, " .,;!?");
    while (word != NULL) {
        to_lowercase(word);
        
        // Check against positive words
        for (int i = 0; i < positive_count; i++) {
            if (strcmp(word, positive_words[i]) == 0) {
                positive_score++;
                break;
            }
        }

        // Check against negative words
        for (int i = 0; i < negative_count; i++) {
            if (strcmp(word, negative_words[i]) == 0) {
                negative_score++;
                break;
            }
        }
        word = strtok(NULL, " .,;!?");
    }

    if (positive_score > negative_score) {
        return "Positive Sentiment";
    } else if (negative_score > positive_score) {
        return "Negative Sentiment";
    } else {
        return "Neutral Sentiment";
    }
}

int main() {
    const char *positive_words[MAX_SENTIMENT_WORDS] = {
        "happy", "good", "excellent", "great", "love", "joy", "wonderful", "fantastic", "amazing", "positive"
    };
    
    const char *negative_words[MAX_SENTIMENT_WORDS] = {
        "sad", "bad", "terrible", "awful", "hate", "angry", "horrible", "worst", "disaster", "negative"
    };

    char input[MAX_INPUT_LENGTH];

    printf("Welcome to the Inquisitive Sentiment Analysis Tool!\n");
    printf("Please enter a sentence for sentiment analysis (or type 'exit' to quit):\n");

    while (1) {
        printf("> ");
        fgets(input, MAX_INPUT_LENGTH, stdin);
        input[strcspn(input, "\n")] = 0; // Remove newline character

        if (strcmp(input, "exit") == 0) {
            break;
        }

        const char *result = analyze_sentiment(input, positive_words, negative_words, MAX_SENTIMENT_WORDS, MAX_SENTIMENT_WORDS);
        printf("Sentiment Analysis Result: %s\n", result);
    }

    printf("Thank you for using the Sentiment Analysis Tool. Goodbye!\n");
    return 0;
}