//GPT-4o-mini DATASET v1.0 Category: Text Summarizer ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_WORDS 1000
#define MAX_SENTENCES 100
#define MAX_WORD_LENGTH 100
#define MAX_LINE_LENGTH 1024

// Structure to hold information about a word
typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFreq;

// Structure to hold information about a sentence
typedef struct {
    char sentence[MAX_LINE_LENGTH];
    int score; // Sum of the frequency of words in the sentence
} Sentence;

// Function prototypes
void preprocess_text(const char *input_text, WordFreq *words, int *word_count, Sentence *sentences, int *sentence_count);
void summarize_text(WordFreq *words, int word_count, Sentence *sentences, int sentence_count);
int compare_word_freq(const void *a, const void *b);
int compare_sent_score(const void *a, const void *b);

// Main Function
int main() {
    const char *input_text = 
        "Natural Language Processing (NLP) is a field of artificial intelligence that focuses on the interaction between computers and humans through natural language. "
        "NLP allows computers to understand, interpret, and produce human languages in a valuable way. "
        "One of the main challenges in NLP is template building, where feasible outcomes need to be developed from the natural language input. "
        "The technology has powerful implications across various domains, including healthcare, finance, and more.";

    WordFreq words[MAX_WORDS];
    Sentence sentences[MAX_SENTENCES];
    int word_count = 0, sentence_count = 0;

    preprocess_text(input_text, words, &word_count, sentences, &sentence_count);
    summarize_text(words, word_count, sentences, sentence_count);

    return 0;
}

// Function to preprocess the text and fill word and sentence frequencies
void preprocess_text(const char *input_text, WordFreq *words, int *word_count, Sentence *sentences, int *sentence_count) {
    char temp_line[MAX_LINE_LENGTH];
    char *sentence_token;
    char *word_token;
    
    // Split sentences based on '.', '!', or '?'
    strcpy(temp_line, input_text);
    sentence_token = strtok(temp_line, ".!?");
    
    while (sentence_token != NULL) {
        strcpy(sentences[*sentence_count].sentence, sentence_token);
        sentences[*sentence_count].score = 0;
        
        // Split each sentence into words
        word_token = strtok(sentence_token, " ,;:\n");
        while (word_token != NULL) {
            bool found = false;
            for (int i = 0; i < *word_count; i++) {
                if (strcmp(words[i].word, word_token) == 0) {
                    words[i].count++;
                    found = true;
                    break;
                }
            }
            // If word is not found, add it to the words list
            if (!found) {
                strcpy(words[*word_count].word, word_token);
                words[*word_count].count = 1;
                (*word_count)++;
            }
            word_token = strtok(NULL, " ,;:\n");
        }
        (*sentence_count)++;
        sentence_token = strtok(NULL, ".!?");
    }
}

// Function to summarize the text based on word frequency
void summarize_text(WordFreq *words, int word_count, Sentence *sentences, int sentence_count) {
    // Calculate score for each sentence based on word frequencies
    for (int i = 0; i < sentence_count; i++) {
        for (char *word = strtok(sentences[i].sentence, " ,;:\n"); word != NULL; word = strtok(NULL, " ,;:\n")) {
            for (int j = 0; j < word_count; j++) {
                if (strcmp(words[j].word, word) == 0) {
                    sentences[i].score += words[j].count;
                    break;
                }
            }
        }
    }

    // Sort sentences by their score
    qsort(sentences, sentence_count, sizeof(Sentence), compare_sent_score);

    // Display top N sentences as the summary
    int summary_length = (sentence_count < 3) ? sentence_count : 3;
    printf("\n----- Summary -----\n");
    for (int i = 0; i < summary_length; i++) {
        printf("%s.\n", sentences[i].sentence);
    }
}

// Comparison function for sorting word frequencies
int compare_word_freq(const void *a, const void *b) {
    return ((WordFreq *)b)->count - ((WordFreq *)a)->count;
}

// Comparison function for sorting sentences by score
int compare_sent_score(const void *a, const void *b) {
    return ((Sentence *)b)->score - ((Sentence *)a)->score;
}