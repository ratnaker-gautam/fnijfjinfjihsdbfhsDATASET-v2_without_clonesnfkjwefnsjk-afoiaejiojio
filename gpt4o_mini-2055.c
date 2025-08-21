//GPT-4o-mini DATASET v1.0 Category: Text Summarizer ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TEXT_LENGTH 10000
#define MAX_SENTENCE_LENGTH 500
#define MAX_SUMMARY_LENGTH 2000
#define MAX_WORDS 1000
#define MAX_KEYWORDS 100

void to_lowercase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

int count_sentences(char *text) {
    int count = 0;
    for (int i = 0; text[i]; i++) {
        if (text[i] == '.' || text[i] == '!' || text[i] == '?') {
            count++;
        }
    }
    return count;
}

void split_sentences(char *text, char sentences[][MAX_SENTENCE_LENGTH], int *num_sentences) {
    char *sentence = strtok(text, ".!?");
    while (sentence != NULL) {
        strcpy(sentences[(*num_sentences)++], sentence);
        sentence = strtok(NULL, ".!?");
    }
}

int word_frequency(char *sentence, char words[][MAX_WORDS], int freq[]) {
    int num_words = 0;
    char *word = strtok(sentence, " ,;:()[]{}\"'\n");
    while (word != NULL) {
        to_lowercase(word);
        int found = 0;
        for (int i = 0; i < num_words; i++) {
            if (strcmp(words[i], word) == 0) {
                freq[i]++;
                found = 1;
                break;
            }
        }
        if (!found) {
            strcpy(words[num_words++], word);
            freq[num_words - 1] = 1;
        }
        word = strtok(NULL, " ,;:()[]{}\"'\n");
    }
    return num_words;
}

void summarize_text(char sentences[][MAX_SENTENCE_LENGTH], int num_sentences) {
    char words[MAX_WORDS][MAX_WORDS];
    int freq[MAX_WORDS] = {0};

    for (int i = 0; i < num_sentences; i++) {
        word_frequency(sentences[i], words, freq);
    }

    // Generate summary based on frequency
    int summary_length = 0;
    for (int i = 0; i < num_sentences; i++) {
        int sentence_score = 0;
        char *sentence_words = strtok(sentences[i], " ,;:()[]{}\"'\n");
        while (sentence_words != NULL) {
            to_lowercase(sentence_words);
            for (int j = 0; j < MAX_WORDS; j++) {
                if (strcmp(words[j], sentence_words) == 0) {
                    sentence_score += freq[j];
                    break;
                }
            }
            sentence_words = strtok(NULL, " ,;:()[]{}\"'\n");
        }
        // If sentence score is high enough, include it in the summary
        if (sentence_score > 1) {
            printf(" %s.\n", sentences[i]);
            summary_length++;
            if (summary_length >= 5) break; // Limit the summary to 5 sentences
        }
    }
}

int main() {
    char text[MAX_TEXT_LENGTH];
    char sentences[MAX_SENTENCE_LENGTH][MAX_SENTENCE_LENGTH];
    int num_sentences = 0;

    // Read input from a file
    FILE *file = fopen("input.txt", "r");
    if (!file) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }
    
    // Load the text into the buffer
    fread(text, sizeof(char), MAX_TEXT_LENGTH, file);
    fclose(file);

    // Split text into sentences
    split_sentences(text, sentences, &num_sentences);

    // Print the original text length
    printf("Original text contains %d sentences.\n", num_sentences);
    
    // Summarizing the text
    printf("\nSummary of the text:\n");
    summarize_text(sentences, num_sentences);
    
    return 0;
}