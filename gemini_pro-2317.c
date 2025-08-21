//GEMINI-pro DATASET v1.0 Category: Text Summarizer ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 100
#define MAX_SENTENCES 10

typedef struct {
    char *word;
    int count;
} word_count;

typedef struct {
    char *sentence;
    int score;
} sentence_score;

int compare_word_counts(const void *a, const void *b) {
    const word_count *wc1 = (const word_count *)a;
    const word_count *wc2 = (const word_count *)b;

    return wc2->count - wc1->count;
}

int compare_sentence_scores(const void *a, const void *b) {
    const sentence_score *ss1 = (const sentence_score *)a;
    const sentence_score *ss2 = (const sentence_score *)b;

    return ss2->score - ss1->score;
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <text file>\n", argv[0]);
        return 1;
    }

    FILE *fp = fopen(argv[1], "r");
    if (fp == NULL) {
        perror("fopen");
        return 1;
    }

    char *text = NULL;
    size_t len = 0;
    ssize_t read;

    while ((read = getline(&text, &len, fp)) != -1) {
        // Do something with the line
    }

    fclose(fp);

    // Split the text into words
    char *words[MAX_WORDS];
    int num_words = 0;

    char *word = strtok(text, " ,.-");
    while (word != NULL && num_words < MAX_WORDS) {
        words[num_words++] = strdup(word);
        word = strtok(NULL, " ,.-");
    }

    // Count the occurrences of each word
    word_count word_counts[MAX_WORDS];
    for (int i = 0; i < num_words; i++) {
        int found = 0;
        for (int j = 0; j < num_words; j++) {
            if (strcmp(words[i], word_counts[j].word) == 0) {
                word_counts[j].count++;
                found = 1;
                break;
            }
        }
        if (!found) {
            word_counts[num_words].word = strdup(words[i]);
            word_counts[num_words++].count = 1;
        }
    }

    // Sort the word counts in descending order
    qsort(word_counts, num_words, sizeof(word_count), compare_word_counts);

    // Split the text into sentences
    char *sentences[MAX_SENTENCES];
    int num_sentences = 0;

    char *sentence = strtok(text, ".?!");
    while (sentence != NULL && num_sentences < MAX_SENTENCES) {
        sentences[num_sentences++] = strdup(sentence);
        sentence = strtok(NULL, ".?!");
    }

    // Score each sentence based on the number of important words it contains
    sentence_score sentence_scores[MAX_SENTENCES];
    for (int i = 0; i < num_sentences; i++) {
        int score = 0;
        char *word = strtok(sentences[i], " ,.-");
        while (word != NULL) {
            for (int j = 0; j < num_words; j++) {
                if (strcmp(word, word_counts[j].word) == 0) {
                    score += word_counts[j].count;
                    break;
                }
            }
            word = strtok(NULL, " ,.-");
        }
        sentence_scores[i].sentence = strdup(sentences[i]);
        sentence_scores[i].score = score;
    }

    // Sort the sentence scores in descending order
    qsort(sentence_scores, num_sentences, sizeof(sentence_score), compare_sentence_scores);

    // Print the summary
    int num_sentences_to_print = num_sentences > 3 ? 3 : num_sentences;
    for (int i = 0; i < num_sentences_to_print; i++) {
        printf("%s\n", sentence_scores[i].sentence);
    }

    // Clean up
    for (int i = 0; i < num_words; i++) {
        free(word_counts[i].word);
    }
    for (int i = 0; i < num_sentences; i++) {
        free(sentence_scores[i].sentence);
    }
    free(text);

    return 0;
}