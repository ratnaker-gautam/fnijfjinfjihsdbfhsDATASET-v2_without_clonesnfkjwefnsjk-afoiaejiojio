//GEMINI-pro DATASET v1.0 Category: Text Summarizer ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Custom configuration options
#define MAX_SENTENCES 10  // Maximum number of sentences in the summary
#define MAX_SUMMARY_LENGTH 100  // Maximum length of the summary in characters
#define SENTENCE_THRESHOLD 0.5  // Threshold for sentence selection
#define STOPWORDS_FILE "stopwords.txt"  // File containing stopwords

// Data structures
typedef struct Sentence {
    char *text;
    double score;
} Sentence;

typedef struct Summary {
    Sentence *sentences;
    int num_sentences;
} Summary;

// Function declarations
Summary summarize_text(char *text);
double sentence_score(char *sentence);
void load_stopwords(char *filename);

// Global variables
char *stopwords[100];
int num_stopwords = 0;

int main() {
    // Load stopwords
    load_stopwords(STOPWORDS_FILE);

    // Get input text from the user
    char *text = malloc(1000);
    printf("Enter text to summarize: ");
    fgets(text, 1000, stdin);

    // Summarize the text
    Summary summary = summarize_text(text);

    // Print the summary
    printf("\nSummary:\n");
    for (int i = 0; i < summary.num_sentences; i++) {
        printf("%s", summary.sentences[i].text);
    }

    return 0;
}

Summary summarize_text(char *text) {
    // Tokenize the text into sentences
    char **sentences = malloc(100);
    int num_sentences = 0;
    char *token = strtok(text, ".");
    while (token != NULL) {
        sentences[num_sentences] = strdup(token);
        num_sentences++;
        token = strtok(NULL, ".");
    }

    // Calculate the score of each sentence
    Sentence *scored_sentences = malloc(num_sentences * sizeof(Sentence));
    for (int i = 0; i < num_sentences; i++) {
        scored_sentences[i].text = sentences[i];
        scored_sentences[i].score = sentence_score(sentences[i]);
    }

    // Select the top sentences for the summary
    Summary summary;
    summary.sentences = malloc(MAX_SENTENCES * sizeof(Sentence));
    summary.num_sentences = 0;
    for (int i = 0; i < num_sentences; i++) {
        if (scored_sentences[i].score >= SENTENCE_THRESHOLD) {
            summary.sentences[summary.num_sentences] = scored_sentences[i];
            summary.num_sentences++;
            if (summary.num_sentences == MAX_SENTENCES) {
                break;
            }
        }
    }

    // Free memory
    for (int i = 0; i < num_sentences; i++) {
        free(sentences[i]);
    }
    free(sentences);
    free(scored_sentences);

    return summary;
}

double sentence_score(char *sentence) {
    // Tokenize the sentence into words
    char **words = malloc(100);
    int num_words = 0;
    char *token = strtok(sentence, " ");
    while (token != NULL) {
        words[num_words] = strdup(token);
        num_words++;
        token = strtok(NULL, " ");
    }

    // Calculate the score of the sentence
    double score = 0.0;
    for (int i = 0; i < num_words; i++) {
        // Check if the word is a stopword
        int is_stopword = 0;
        for (int j = 0; j < num_stopwords; j++) {
            if (strcmp(words[i], stopwords[j]) == 0) {
                is_stopword = 1;
                break;
            }
        }

        // Add to the score if the word is not a stopword
        if (!is_stopword) {
            score += 1.0 / num_words;
        }
    }

    // Free memory
    for (int i = 0; i < num_words; i++) {
        free(words[i]);
    }
    free(words);

    return score;
}

void load_stopwords(char *filename) {
    // Open the stopwords file
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        perror("Error opening stopwords file");
        exit(1);
    }

    // Read the stopwords into the array
    char buffer[100];
    while (fgets(buffer, 100, fp) != NULL) {
        stopwords[num_stopwords] = strdup(buffer);
        num_stopwords++;
    }

    // Close the file
    fclose(fp);
}