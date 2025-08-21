//GPT-4o-mini DATASET v1.0 Category: Sentiment analysis tool ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SENTENCES 100
#define MAX_WORDS 100
#define MAX_WORD_LENGTH 20

typedef struct {
    char word[MAX_WORD_LENGTH];
    int sentiment; // 1 for positive, -1 for negative, 0 for neutral
} SentimentWord;

typedef struct {
    SentimentWord words[MAX_WORDS];
    int count;
} SentimentDictionary;

SentimentDictionary create_dictionary() {
    SentimentDictionary dict;
    dict.count = 0;
    return dict;
}

int add_word(SentimentDictionary *dict, const char *word, int sentiment) {
    if (dict->count < MAX_WORDS) {
        strncpy(dict->words[dict->count].word, word, MAX_WORD_LENGTH);
        dict->words[dict->count].sentiment = sentiment;
        dict->count++;
        return 1;
    }
    return 0;
}

int get_sentiment(const SentimentDictionary *dict, const char *word) {
    for (int i = 0; i < dict->count; i++) {
        if (strcmp(dict->words[i].word, word) == 0) {
            return dict->words[i].sentiment;
        }
    }
    return 0; // Default to neutral if not found
}

void analyze_sentence(const SentimentDictionary *dict, const char *sentence, int *positive, int *negative) {
    char temp_sentence[MAX_WORD_LENGTH * MAX_WORDS];
    strcpy(temp_sentence, sentence);
    
    char *token = strtok(temp_sentence, " ");
    while (token != NULL) {
        int sentiment = get_sentiment(dict, token);
        if (sentiment > 0) {
            (*positive)++;
        } else if (sentiment < 0) {
            (*negative)++;
        }
        token = strtok(NULL, " ");
    }
}

int main() {
    SentimentDictionary dict = create_dictionary();
    
    // Add some example words to our sentiment dictionary
    add_word(&dict, "happy", 1);
    add_word(&dict, "joy", 1);
    add_word(&dict, "great", 1);
    add_word(&dict, "love", 1);
    add_word(&dict, "wonderful", 1);
    add_word(&dict, "sad", -1);
    add_word(&dict, "hate", -1);
    add_word(&dict, "bad", -1);
    add_word(&dict, "terrible", -1);
    add_word(&dict, "awful", -1);

    char sentences[MAX_SENTENCES][MAX_WORD_LENGTH * MAX_WORDS];
    int num_sentences = 0;

    printf("Enter sentences for sentiment analysis (type 'exit' to finish):\n");
    while (num_sentences < MAX_SENTENCES) {
        printf("Sentence %d: ", num_sentences + 1);
        fgets(sentences[num_sentences], sizeof(sentences[num_sentences]), stdin);
        
        // Remove newline character from input
        sentences[num_sentences][strcspn(sentences[num_sentences], "\n")] = 0;

        if (strcmp(sentences[num_sentences], "exit") == 0) {
            break;
        }

        num_sentences++;
    }

    for (int i = 0; i < num_sentences; i++) {
        int positive = 0;
        int negative = 0;
        
        analyze_sentence(&dict, sentences[i], &positive, &negative);

        printf("Analysis of Sentence %d: '%s'\n", i + 1, sentences[i]);
        printf("Positive words: %d, Negative words: %d\n", positive, negative);
    }

    return 0;
}