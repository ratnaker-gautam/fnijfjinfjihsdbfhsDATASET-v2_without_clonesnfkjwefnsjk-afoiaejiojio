//GPT-4o-mini DATASET v1.0 Category: Sentiment analysis tool ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TEXT_LENGTH 1000
#define MAX_WORD_LENGTH 50
#define MAX_WORD_COUNT 100
#define POSITIVE_WORDS_FILE "positive-words.txt"
#define NEGATIVE_WORDS_FILE "negative-words.txt"

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

char* get_word(FILE* file) {
    static char word[MAX_WORD_LENGTH];
    if (fscanf(file, "%49s", word) != 1) {
        return NULL;
    }
    return word;
}

void load_sentiment_words(const char* filename, WordCount* words, int* total_words) {
    FILE* file = fopen(filename, "r");
    if (!file) {
        fprintf(stderr, "Could not open file %s\n", filename);
        exit(EXIT_FAILURE);
    }
    
    while (1) {
        char* word = get_word(file);
        if (word == NULL) break;
        strcpy(words[*total_words].word, word);
        words[*total_words].count = 0;
        (*total_words)++;
    }
    fclose(file);
}

int is_word_in_list(const char* word, WordCount* words, int total_words) {
    for (int i = 0; i < total_words; i++) {
        if (strcmp(word, words[i].word) == 0) {
            return i;  // return index of the found word
        }
    }
    return -1;  // word not found
}

void analyze_sentiment(const char* text, WordCount* positive_words, int positive_count,
                       WordCount* negative_words, int negative_count) {
    char* token = strtok((char*)text, " ");
    while (token != NULL) {
        int pos_index = is_word_in_list(token, positive_words, positive_count);
        int neg_index = is_word_in_list(token, negative_words, negative_count);

        if (pos_index != -1) {
            positive_words[pos_index].count++;
        }
        if (neg_index != -1) {
            negative_words[neg_index].count++;
        }
        token = strtok(NULL, " ");
    }

    // Calculate overall sentiment
    int total_positive = 0;
    int total_negative = 0;
    
    for (int i = 0; i < positive_count; i++) {
        total_positive += positive_words[i].count;
    }
    for (int i = 0; i < negative_count; i++) {
        total_negative += negative_words[i].count;
    }

    printf("Sentiment Analysis Results:\n");
    printf("Positive words count: %d\n", total_positive);
    printf("Negative words count: %d\n", total_negative);
    if (total_positive > total_negative) {
        printf("Overall sentiment: Positive\n");
    } else if (total_negative > total_positive) {
        printf("Overall sentiment: Negative\n");
    } else {
        printf("Overall sentiment: Neutral\n");
    }
}

int main() {
    char text[MAX_TEXT_LENGTH];
    WordCount positive_words[MAX_WORD_COUNT];
    WordCount negative_words[MAX_WORD_COUNT];
    int positive_count = 0;
    int negative_count = 0;

    load_sentiment_words(POSITIVE_WORDS_FILE, positive_words, &positive_count);
    load_sentiment_words(NEGATIVE_WORDS_FILE, negative_words, &negative_count);

    printf("Enter text for sentiment analysis:\n");
    fgets(text, MAX_TEXT_LENGTH, stdin);
    text[strcspn(text, "\n")] = 0; // Remove newline character

    analyze_sentiment(text, positive_words, positive_count, negative_words, negative_count);

    return 0;
}