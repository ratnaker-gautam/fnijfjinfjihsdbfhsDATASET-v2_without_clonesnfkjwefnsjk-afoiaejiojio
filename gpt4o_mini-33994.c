//GPT-4o-mini DATASET v1.0 Category: Sentiment analysis tool ; Style: careful
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 256
#define POSITIVE_WORDS 5
#define NEGATIVE_WORDS 5

const char *positive_words[POSITIVE_WORDS] = {
    "happy", "joy", "love", "great", "fantastic"
};

const char *negative_words[NEGATIVE_WORDS] = {
    "sad", "hate", "bad", "terrible", "awful"
};

void to_lowercase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

int contains_word(const char *sentence, const char *word) {
    return strstr(sentence, word) != NULL;
}

void analyze_sentiment(char *sentence) {
    int positive_count = 0;
    int negative_count = 0;

    for (int i = 0; i < POSITIVE_WORDS; i++) {
        if (contains_word(sentence, positive_words[i])) {
            positive_count++;
        }
    }

    for (int i = 0; i < NEGATIVE_WORDS; i++) {
        if (contains_word(sentence, negative_words[i])) {
            negative_count++;
        }
    }

    if (positive_count > negative_count) {
        printf("Sentiment: Positive\n");
    } else if (negative_count > positive_count) {
        printf("Sentiment: Negative\n");
    } else {
        printf("Sentiment: Neutral\n");
    }
}

int main() {
    char sentence[MAX_LENGTH];

    printf("Welcome to the Simple Sentiment Analysis Tool!\n");
    printf("Please enter a sentence (type 'exit' to quit):\n");

    while (1) {
        printf("> ");
        fgets(sentence, sizeof(sentence), stdin);

        // Remove newline character from input
        size_t len = strlen(sentence);
        if (len > 0 && sentence[len - 1] == '\n') {
            sentence[len - 1] = '\0';
        }

        // Check for exit condition
        if (strcmp(sentence, "exit") == 0) {
            printf("Exiting the tool. Goodbye!\n");
            break;
        }

        // Convert input sentence to lowercase
        to_lowercase(sentence);

        // Analyze sentiment of the input sentence
        analyze_sentiment(sentence);
    }

    return 0;
}