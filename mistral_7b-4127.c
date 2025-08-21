//MISTRAL-7B DATASET v1.0 Category: Sentiment analysis tool ; Style: detailed
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define WORD_LEN 50

// Predefined sentiment labels
#define NEGATIVE -1
#define NEUTRAL 0
#define POSITIVE 1

// Hashmap structure for storing words and their sentiment labels
typedef struct {
    char word[WORD_LEN];
    int sentiment;
} HashmapEntry;

HashmapEntry hashmap[MAX_WORDS];
int num_words = 0;

// Hash function for mapping words to hashmap indices
int hash(char *word) {
    int hash = 0;
    int i;

    for (i = 0; word[i] != '\0'; i++) {
        hash += tolower(word[i]);
    }

    return hash % MAX_WORDS;
}

// Initialize the hashmap with predefined words and their sentiment labels
void initialize_hashmap() {
    int i;
    char words[][WORD_LEN] = {
        "happy", "joy", "love", "excited", "good", "great", "nice", "pleased", "satisfied", "amazing",
        "terrible", "bad", "hate", "angry", "sad", "depressed", "miserable", "disappointed", "frustrated", "awful"
    };

    for (i = 0; i < 20; i++) {
        strcpy(hashmap[i].word, words[i]);
        hashmap[i].sentiment = POSITIVE;
    }

    for (i = 20; i < 40; i++) {
        strcpy(hashmap[i].word, words[i-20]);
        hashmap[i].sentiment = NEGATIVE;
    }
}

// Function to analyze the sentiment of a given text
int analyze_sentiment(char *text) {
    int i, word_index, sentiment_sum = 0;
    char words[100][WORD_LEN];
    int num_words_in_text = 0;

    // Tokenize the text into words and calculate sentiment for each word
    for (i = 0; text[i] != '\0'; i++) {
        if (text[i] == ' ') {
            words[num_words_in_text][i] = '\0';
            num_words_in_text++;
        }
    }

    words[num_words_in_text][i] = '\0';

    for (i = 0; i < num_words_in_text; i++) {
        word_index = hash(words[i]);

        sentiment_sum += hashmap[word_index].sentiment;
    }

    // Return the average sentiment label for the text
    return sentiment_sum / num_words_in_text;
}

int main() {
    char text[100][100];
    int i, sentiment;

    initialize_hashmap();

    strcpy(text[0], "I am so happy today!");
    sentiment = analyze_sentiment(text[0]);
    printf("Sentiment of text 1: %s -> %s\n", text[0], sentiment > 0 ? "Positive" : sentiment < 0 ? "Negative" : "Neutral");

    strcpy(text[1], "I am really sad and depressed today.");
    sentiment = analyze_sentiment(text[1]);
    printf("Sentiment of text 2: %s -> %s\n", text[1], sentiment > 0 ? "Positive" : sentiment < 0 ? "Negative" : "Neutral");

    strcpy(text[2], "The weather is really nice today.");
    sentiment = analyze_sentiment(text[2]);
    printf("Sentiment of text 3: %s -> %s\n", text[2], sentiment > 0 ? "Positive" : sentiment < 0 ? "Negative" : "Neutral");

    return 0;
}