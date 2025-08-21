//GPT-4o-mini DATASET v1.0 Category: Text Summarizer ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TEXT_SIZE 10000
#define MAX_SENTENCE_SIZE 200
#define MAX_SUMMARY_SIZE 1000
#define MAX_NUM_SENTENCES 100

typedef struct {
    char sentences[MAX_NUM_SENTENCES][MAX_SENTENCE_SIZE];
    int count;
} Sentences;

void load_text(const char *filename, char *text) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Error opening file");
        exit(EXIT_FAILURE);
    }
    
    fread(text, sizeof(char), MAX_TEXT_SIZE, file);
    fclose(file);
}

void split_into_sentences(char *text, Sentences *sentences) {
    char *token = strtok(text, ".!?:;");
    while (token != NULL) {
        if (sentences->count < MAX_NUM_SENTENCES) {
            strncpy(sentences->sentences[sentences->count], token, MAX_SENTENCE_SIZE - 1);
            sentences->sentences[sentences->count][MAX_SENTENCE_SIZE - 1] = '\0'; // Null-terminate
            sentences->count++;
        }
        token = strtok(NULL, ".!?:;");
    }
}

int count_words(const char *sentence) {
    int count = 0;
    char *token = strtok((char *)sentence, " ");
    while (token != NULL) {
        count++;
        token = strtok(NULL, " ");
    }
    return count;
}

void rank_sentences(Sentences *sentences, int *ranks) {
    for (int i = 0; i < sentences->count; i++) {
        ranks[i] = count_words(sentences->sentences[i]);
    }
}

void summarize(Sentences *sentences, int *ranks, int summary_length, char *summary) {
    int max_items = summary_length < sentences->count ? summary_length : sentences->count;
    int summary_index = 0;

    for (int i = 0; i < max_items; i++) {
        // Find the index of the maximum ranking sentence
        int max_rank_index = 0;
        for (int j = 1; j < sentences->count; j++) {
            if (ranks[j] > ranks[max_rank_index]) {
                max_rank_index = j;
            }
        }
        
        // Append the highest ranked sentence to the summary
        if (summary_index + strlen(sentences->sentences[max_rank_index]) + 1 < MAX_SUMMARY_SIZE) {
            strcat(summary, sentences->sentences[max_rank_index]);
            strcat(summary, " ");
            summary_index += strlen(sentences->sentences[max_rank_index]) + 1; // Update index including space
        }
        
        // Mark the sentence as processed
        ranks[max_rank_index] = -1; // Set to -1 so it won't be selected again
    }
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <filename> <summary_length>\n", argv[0]);
        return EXIT_FAILURE;
    }

    char text[MAX_TEXT_SIZE] = {0};
    load_text(argv[1], text);
    
    Sentences sentences = { .count = 0 };
    split_into_sentences(text, &sentences);

    int summary_length = atoi(argv[2]);
    if (summary_length <= 0 || summary_length > MAX_NUM_SENTENCES) {
        fprintf(stderr, "Summary length must be between 1 and %d\n", MAX_NUM_SENTENCES);
        return EXIT_FAILURE;
    }

    int ranks[MAX_NUM_SENTENCES] = {0};
    rank_sentences(&sentences, ranks);

    char summary[MAX_SUMMARY_SIZE] = {0};
    summarize(&sentences, ranks, summary_length, summary);

    printf("Summary:\n%s\n", summary);
    return EXIT_SUCCESS;
}