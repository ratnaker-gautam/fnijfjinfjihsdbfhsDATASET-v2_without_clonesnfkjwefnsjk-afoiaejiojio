//GPT-4o-mini DATASET v1.0 Category: Sentiment analysis tool ; Style: real-life
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_LENGTH 256
#define POSITIVE_WORDS 6
#define NEGATIVE_WORDS 6

const char *positive_list[POSITIVE_WORDS] = {
    "good", "happy", "great", "awesome", "love", "best"
};

const char *negative_list[NEGATIVE_WORDS] = {
    "bad", "sad", "terrible", "hate", "worst", "awful"
};

int contains_word(const char *word_list[], const char *word, int list_size) {
    for (int i = 0; i < list_size; i++) {
        if (strcmp(word_list[i], word) == 0) {
            return 1; // Found the word in the list
        }
    }
    return 0; // Word not found
}

void analyze_sentiment(const char *sentence) {
    char temp_sentence[MAX_LENGTH];
    strcpy(temp_sentence, sentence);

    // Tokenize the sentence to get individual words
    char *token = strtok(temp_sentence, " ");
    int positive_count = 0, negative_count = 0;

    while (token != NULL) {
        if (contains_word(positive_list, token, POSITIVE_WORDS)) {
            positive_count++;
        }
        if (contains_word(negative_list, token, NEGATIVE_WORDS)) {
            negative_count++;
        }
        token = strtok(NULL, " ");
    }

    // Determine the overall sentiment
    if (positive_count > negative_count) {
        printf("The sentiment of the given sentence is: Positive\n");
    } else if (negative_count > positive_count) {
        printf("The sentiment of the given sentence is: Negative\n");
    } else if (positive_count == 0 && negative_count == 0) {
        printf("The sentiment of the given sentence is: Neutral\n");
    } else {
        printf("The sentiment of the given sentence is: Neutral\n");
    }
    
    // Print counts
    printf("Positive words count: %d\n", positive_count);
    printf("Negative words count: %d\n", negative_count);
}

int main() {
    char sentence[MAX_LENGTH];

    printf("Welcome to the Sentiment Analysis Tool!\n");
    printf("Please enter a sentence to analyze its sentiment:\n");
    fgets(sentence, sizeof(sentence), stdin);

    // Remove newline character at the end if present
    size_t len = strlen(sentence);
    if (len > 0 && sentence[len - 1] == '\n') {
        sentence[len - 1] = '\0';
    }

    analyze_sentiment(sentence);

    return 0;
}