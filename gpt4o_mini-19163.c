//GPT-4o-mini DATASET v1.0 Category: Text Summarizer ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Maximum number of characters in a sentence
#define MAX_SENTENCE_LENGTH 512
// Maximum number of sentences allowed in a text
#define MAX_SENTENCES 100

// Structure to hold sentences and their respective scores
typedef struct {
    char sentence[MAX_SENTENCE_LENGTH];
    int score;
} Sentence;

// Function to calculate the score of a sentence based on word frequency
int calculate_score(char *sentence, char *keywords[], int keyword_count) {
    int score = 0;
    char *word;
    
    // Tokenize the sentence
    word = strtok(sentence, " ,.!?;");
    while (word != NULL) {
        for (int i = 0; i < keyword_count; i++) {
            if (strcasecmp(word, keywords[i]) == 0) {
                score++;
                break;
            }
        }
        word = strtok(NULL, " ,.!?;");
    }
    return score;
}

// Function to summarize the text based on keyword matching
void summarize_text(char *text, char *keywords[], int keyword_count, Sentence *sentences, int *sentence_count) {
    char *token;
    *sentence_count = 0;

    // Tokenize the text into sentences
    token = strtok(text, "\n");
    while (token != NULL) {
        // Calculate score for the current sentence
        sentences[*sentence_count].score = calculate_score(token, keywords, keyword_count);
        strncpy(sentences[*sentence_count].sentence, token, MAX_SENTENCE_LENGTH);
        sentences[*sentence_count].sentence[MAX_SENTENCE_LENGTH - 1] = '\0'; // Ensure null termination
        (*sentence_count)++;
        token = strtok(NULL, "\n");
    }
}

// Function to sort sentences by their score in descending order
void sort_sentences(Sentence *sentences, int sentence_count) {
    for (int i = 0; i < sentence_count - 1; i++) {
        for (int j = 0; j < sentence_count - i - 1; j++) {
            if (sentences[j].score < sentences[j + 1].score) {
                // Swap sentences
                Sentence temp = sentences[j];
                sentences[j] = sentences[j + 1];
                sentences[j + 1] = temp;
            }
        }
    }
}

// Function to print the summarized sentences
void print_summary(Sentence *sentences, int sentence_count, int summary_length) {
    printf("Summary:\n");
    for (int i = 0; i < summary_length && i < sentence_count; i++) {
        printf("%s (Score: %d)\n", sentences[i].sentence, sentences[i].score);
    }
}

int main() {
    // Sample text input
    char text[] =
        "The sun is shining brightly. The weather is perfect for a picnic. "
        "Animals are out and about. The flowers are blooming. It is a beautiful day. "
        "Children are playing in the park. Everyone seems happy. Sunshine makes everything better.";

    // Keywords to be searched in the text
    char *keywords[] = {"sun", "happy", "beautiful", "weather", "flowers"};
    int keyword_count = sizeof(keywords) / sizeof(keywords[0]);

    // Structure to hold sentences
    Sentence sentences[MAX_SENTENCES];
    int sentence_count;

    // Summarize the text
    summarize_text(text, keywords, keyword_count, sentences, &sentence_count);

    // Sort sentences by score
    sort_sentences(sentences, sentence_count);

    // Print the summary with top 3 sentences
    print_summary(sentences, sentence_count, 3);
    
    return 0;
}