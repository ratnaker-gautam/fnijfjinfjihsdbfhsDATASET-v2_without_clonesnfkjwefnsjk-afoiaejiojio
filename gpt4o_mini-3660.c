//GPT-4o-mini DATASET v1.0 Category: Sentiment analysis tool ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SENTENCE_LENGTH 256
#define MAX_WORDS 50
#define POSITIVE_WORDS_FILE "positive-words.txt"
#define NEGATIVE_WORDS_FILE "negative-words.txt"

// Function prototypes
void to_lowercase(char *str);
int load_wordlist(const char *filename, char words[][MAX_WORDS], int max_words);
int analyze_sentence(const char *sentence, char positive_words[][MAX_WORDS], int positive_count, 
                      char negative_words[][MAX_WORDS], int negative_count);
void get_sentiment(int sentiment_score);

int main() {
    char positive_words[MAX_WORDS][MAX_WORDS];
    char negative_words[MAX_WORDS][MAX_WORDS];
    char sentence[MAX_SENTENCE_LENGTH];
    
    int positive_count = load_wordlist(POSITIVE_WORDS_FILE, positive_words, MAX_WORDS);
    int negative_count = load_wordlist(NEGATIVE_WORDS_FILE, negative_words, MAX_WORDS);

    if (positive_count < 0 || negative_count < 0) {
        fprintf(stderr, "Error loading word lists\n");
        return EXIT_FAILURE;
    }

    printf("Enter a sentence for sentiment analysis: ");
    fgets(sentence, sizeof(sentence), stdin);
    sentence[strcspn(sentence, "\n")] = '\0';  // Remove newline character

    int sentiment_score = analyze_sentence(sentence, positive_words, positive_count, 
                                            negative_words, negative_count);
    get_sentiment(sentiment_score);

    return EXIT_SUCCESS;
}

void to_lowercase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower((unsigned char)str[i]);
    }
}

int load_wordlist(const char *filename, char words[][MAX_WORDS], int max_words) {
    FILE *file = fopen(filename, "r");
    if (!file) return -1;

    int count = 0;
    while (count < max_words && fgets(words[count], MAX_WORDS, file)) {
        char *newline = strchr(words[count], '\n');
        if (newline) *newline = '\0';  // Remove the newline character
        count++;
    }
    fclose(file);
    return count;
}

int analyze_sentence(const char *sentence, char positive_words[][MAX_WORDS], int positive_count, 
                     char negative_words[][MAX_WORDS], int negative_count) {
    char *token;
    char sentence_copy[MAX_SENTENCE_LENGTH];
    strcpy(sentence_copy, sentence);
    to_lowercase(sentence_copy);

    int score = 0;
    token = strtok(sentence_copy, " ");
    
    while (token != NULL) {
        for (int i = 0; i < positive_count; i++) {
            if (strcmp(token, positive_words[i]) == 0) {
                score++;
                break;
            }
        }
        for (int j = 0; j < negative_count; j++) {
            if (strcmp(token, negative_words[j]) == 0) {
                score--;
                break;
            }
        }
        token = strtok(NULL, " ");
    }
    return score;
}

void get_sentiment(int sentiment_score) {
    if (sentiment_score > 0) {
        printf("The sentiment of the sentence is positive with a score of %d.\n", sentiment_score);
    } else if (sentiment_score < 0) {
        printf("The sentiment of the sentence is negative with a score of %d.\n", sentiment_score);
    } else {
        printf("The sentiment of the sentence is neutral.\n");
    }
}