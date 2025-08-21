//GPT-4o-mini DATASET v1.0 Category: Sentiment analysis tool ; Style: mathematical
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_TEXT_LENGTH 1000
#define MAX_WORD_LENGTH 20
#define POSITIVE_SCORE 1
#define NEGATIVE_SCORE -1

// Function to convert text to lowercase
void to_lowercase(char *text) {
    for (int i = 0; text[i]; i++) {
        text[i] = tolower(text[i]);
    }
}

// Function to determine the sentiment of a word
int sentiment_score(const char *word) {
    // Sample positive and negative words
    const char *positive_words[] = {"good", "happy", "joy", "love", "excellent", "great", "amazing", "wonderful"};
    const char *negative_words[] = {"bad", "sad", "hate", "terrible", "awful", "horrible", "worse", "disappointing"};
    
    for (int i = 0; i < sizeof(positive_words)/sizeof(positive_words[0]); i++) {
        if (strcmp(word, positive_words[i]) == 0) {
            return POSITIVE_SCORE;
        }
    }

    for (int i = 0; i < sizeof(negative_words)/sizeof(negative_words[0]); i++) {
        if (strcmp(word, negative_words[i]) == 0) {
            return NEGATIVE_SCORE;
        }
    }
    
    return 0; // neutral score for unrecognized words
}

// Function to analyze sentiment of a text
void analyze_sentiment(const char *text) {
    char words[MAX_TEXT_LENGTH][MAX_WORD_LENGTH];
    char temp[MAX_TEXT_LENGTH];
    int sentiment_sum = 0;
    int word_count = 0;

    // Copy text to temporary variable to manipulate
    strcpy(temp, text);
    to_lowercase(temp);

    // Tokenize the input text into words
    char *token = strtok(temp, " ");
    while (token != NULL) {
        strncpy(words[word_count], token, MAX_WORD_LENGTH - 1);
        words[word_count][MAX_WORD_LENGTH - 1] = '\0'; // Null-terminate
        sentiment_sum += sentiment_score(words[word_count]);
        word_count++;
        token = strtok(NULL, " ");
    }

    // Determine overall sentiment
    if (sentiment_sum > 0) {
        printf("The sentiment of the text is Positive with a score of %d.\n", sentiment_sum);
    } else if (sentiment_sum < 0) {
        printf("The sentiment of the text is Negative with a score of %d.\n", sentiment_sum);
    } else {
        printf("The sentiment of the text is Neutral with a score of %d.\n", sentiment_sum);
    }
}

int main() {
    char input_text[MAX_TEXT_LENGTH];

    printf("Enter your text for sentiment analysis (max 1000 characters):\n");
    fgets(input_text, sizeof(input_text), stdin);
   
    // Remove newline character if present
    input_text[strcspn(input_text, "\n")] = 0;

    analyze_sentiment(input_text);
    return 0;
}