//GEMINI-pro DATASET v1.0 Category: Text Summarizer ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SENTENCES 100
#define MAX_WORDS_PER_SENTENCE 100
#define MAX_WORD_LENGTH 100

typedef struct {
    char words[MAX_WORDS_PER_SENTENCE][MAX_WORD_LENGTH];
    int num_words;
} sentence;

typedef struct {
    sentence sentences[MAX_SENTENCES];
    int num_sentences;
} text;

// Read a text from a file
text read_text(char *filename) {
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        perror("Error opening file");
        exit(EXIT_FAILURE);
    }

    text t;
    t.num_sentences = 0;

    char line[1024];
    while (fgets(line, sizeof(line), fp) != NULL) {
        // Split the line into words
        char *words[MAX_WORDS_PER_SENTENCE];
        int num_words = 0;
        char *word = strtok(line, " .!?");
        while (word != NULL) {
            strcpy(words[num_words++], word);
            word = strtok(NULL, " .!?");
        }

        // Create a sentence and add it to the text
        sentence s;
        s.num_words = num_words;
        for (int i = 0; i < num_words; i++) {
            strcpy(s.words[i], words[i]);
        }
        t.sentences[t.num_sentences++] = s;
    }

    fclose(fp);

    return t;
}

// Summarize a text
text summarize_text(text t) {
    text summary;
    summary.num_sentences = 0;

    // Find the most important sentences
    int scores[MAX_SENTENCES];
    for (int i = 0; i < t.num_sentences; i++) {
        scores[i] = 0;
        for (int j = 0; j < t.sentences[i].num_words; j++) {
            // Give more weight to important words
            if (strcmp(t.sentences[i].words[j], "important") == 0) {
                scores[i] += 10;
            } else if (strcmp(t.sentences[i].words[j], "very") == 0) {
                scores[i] += 5;
            } else if (strcmp(t.sentences[i].words[j], "most") == 0) {
                scores[i] += 3;
            } else {
                scores[i] += 1;
            }
        }
    }

    // Sort the sentences by score
    for (int i = 0; i < t.num_sentences - 1; i++) {
        for (int j = i + 1; j < t.num_sentences; j++) {
            if (scores[i] < scores[j]) {
                int temp = scores[i];
                scores[i] = scores[j];
                scores[j] = temp;

                sentence temp2 = t.sentences[i];
                t.sentences[i] = t.sentences[j];
                t.sentences[j] = temp2;
            }
        }
    }

    // Add the most important sentences to the summary
    for (int i = 0; i < t.num_sentences; i++) {
        if (summary.num_sentences >= 5) {
            break;
        }
        summary.sentences[summary.num_sentences++] = t.sentences[i];
    }

    return summary;
}

// Print a text
void print_text(text t) {
    for (int i = 0; i < t.num_sentences; i++) {
        for (int j = 0; j < t.sentences[i].num_words; j++) {
            printf("%s ", t.sentences[i].words[j]);
        }
        printf("\n");
    }
}

int main() {
    text t = read_text("input.txt");
    text summary = summarize_text(t);
    print_text(summary);
    return 0;
}