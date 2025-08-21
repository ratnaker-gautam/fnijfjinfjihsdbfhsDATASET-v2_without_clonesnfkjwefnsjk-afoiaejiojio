//GPT-4o-mini DATASET v1.0 Category: Sentiment analysis tool ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SENTENCES 100
#define MAX_WORD_LENGTH 50
#define POSITIVE_WORDS_FILE "positive_words.txt"
#define NEGATIVE_WORDS_FILE "negative_words.txt"

typedef struct {
    char sentences[MAX_SENTENCES][256];
    int sentence_count;
} Document;

typedef struct {
    char *positive_words[100];
    int positive_count;
    char *negative_words[100];
    int negative_count;
} SentimentDictionary;

// Function prototypes
void load_sentiment_words(SentimentDictionary *dict);
void analyze_sentiment(Document *doc, SentimentDictionary *dict);
void print_sentiment_results(int positive, int negative);

int main() {
    Document doc;
    SentimentDictionary dict;
    
    // Load sentiment words
    load_sentiment_words(&dict);

    // Initialize document with hardcoded sentences for analysis
    doc.sentence_count = 5;
    strcpy(doc.sentences[0], "I love programming.");
    strcpy(doc.sentences[1], "This is a bad day.");
    strcpy(doc.sentences[2], "I feel great about this project.");
    strcpy(doc.sentences[3], "I am very unhappy with the results.");
    strcpy(doc.sentences[4], "Learning new things is amazing!");

    // Analyze sentiment
    analyze_sentiment(&doc, &dict);

    return 0;
}

void load_sentiment_words(SentimentDictionary *dict) {
    FILE *pos_file = fopen(POSITIVE_WORDS_FILE, "r");
    FILE *neg_file = fopen(NEGATIVE_WORDS_FILE, "r");
    char buffer[MAX_WORD_LENGTH];

    dict->positive_count = 0;
    dict->negative_count = 0;

    if (pos_file) {
        while (fgets(buffer, sizeof(buffer), pos_file) && dict->positive_count < 100) {
            buffer[strcspn(buffer, "\n")] = 0; // Remove newline character
            dict->positive_words[dict->positive_count] = strdup(buffer);
            dict->positive_count++;
        }
        fclose(pos_file);
    } else {
        printf("Could not load positive words.\n");
    }

    if (neg_file) {
        while (fgets(buffer, sizeof(buffer), neg_file) && dict->negative_count < 100) {
            buffer[strcspn(buffer, "\n")] = 0; // Remove newline character
            dict->negative_words[dict->negative_count] = strdup(buffer);
            dict->negative_count++;
        }
        fclose(neg_file);
    } else {
        printf("Could not load negative words.\n");
    }
}

void analyze_sentiment(Document *doc, SentimentDictionary *dict) {
    int positive = 0, negative = 0;

    for (int i = 0; i < doc->sentence_count; i++) {
        char *sentence = doc->sentences[i];
        char *word = strtok(sentence, " ");
        
        while (word) {
            for (int j = 0; j < dict->positive_count; j++) {
                if (strcmp(word, dict->positive_words[j]) == 0) {
                    positive++;
                    break;
                }
            }
            for (int k = 0; k < dict->negative_count; k++) {
                if (strcmp(word, dict->negative_words[k]) == 0) {
                    negative++;
                    break;
                }
            }
            word = strtok(NULL, " ");
        }
    }
    
    print_sentiment_results(positive, negative);
}

void print_sentiment_results(int positive, int negative) {
    printf("Sentiment Analysis Results:\n");
    printf("Positive words count: %d\n", positive);
    printf("Negative words count: %d\n", negative);
    
    if (positive > negative) {
        printf("Overall sentiment: Positive\n");
    } else if (negative > positive) {
        printf("Overall sentiment: Negative\n");
    } else {
        printf("Overall sentiment: Neutral\n");
    }
}