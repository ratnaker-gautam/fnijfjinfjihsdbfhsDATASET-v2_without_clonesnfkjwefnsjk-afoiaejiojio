//GPT-4o-mini DATASET v1.0 Category: Text Summarizer ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LEN 1000
#define MAX_SENTENCES 100
#define MAX_WORDS 100
#define MAX_WORD_LENGTH 50

typedef struct {
    char sentence[MAX_LEN];
    int score;
} Sentence;

char** tokenize(char *text, int *word_count);
int count_sentences(const char *text);
void extract_sentences(const char *text, Sentence *sentences, int *count);
void compute_sentence_scores(Sentence *sentences, int count, char **words, int word_count);
void sort_sentences(Sentence *sentences, int count);
void print_summary(Sentence *sentences, int count, int num_summary_sentences);

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        perror("Error opening file");
        return 1;
    }

    char text[MAX_LEN];
    size_t idx = 0;
    while (fgets(text + idx, MAX_LEN - idx, file) != NULL) {
        idx += strlen(text + idx);
        if (idx >= MAX_LEN) break;
    }
    fclose(file);

    // Extract words
    int word_count = 0;
    char **words = tokenize(text, &word_count);
    if (words == NULL) {
        fprintf(stderr, "Failed to tokenize the text.\n");
        return 1;
    }

    // Extract sentences
    Sentence sentences[MAX_SENTENCES];
    int sentence_count = 0;
    extract_sentences(text, sentences, &sentence_count);

    // Compute scores for sentences
    compute_sentence_scores(sentences, sentence_count, words, word_count);

    // Sort sentences based on scores
    sort_sentences(sentences, sentence_count);

    // Print summary
    int num_summary_sentences = 5; // Change as needed
    print_summary(sentences, sentence_count, num_summary_sentences);

    // Free allocated memory for words
    for (int i = 0; i < word_count; i++) {
        free(words[i]);
    }
    free(words);

    return 0;
}

char** tokenize(char *text, int *word_count) {
    char **words = malloc(MAX_WORDS * sizeof(char *));
    char *word = strtok(text, " \t\n");
    *word_count = 0;

    while (word != NULL) {
        words[*word_count] = malloc((strlen(word) + 1) * sizeof(char));
        strcpy(words[*word_count], word);
        (*word_count)++;
        word = strtok(NULL, " \t\n");
        if (*word_count >= MAX_WORDS) break;
    }
    return words;
}

int count_sentences(const char *text) {
    int count = 0;
    for (int i = 0; text[i] != '\0'; i++) {
        if (text[i] == '.' || text[i] == '!' || text[i] == '?') {
            count++;
        }
    }
    return count;
}

void extract_sentences(const char *text, Sentence *sentences, int *count) {
    char *text_copy = strdup(text);
    char *sentence = strtok(text_copy, ".!?");
    *count = 0;

    while (sentence != NULL && *count < MAX_SENTENCES) {
        strcpy(sentences[*count].sentence, sentence);
        sentences[*count].score = 0;
        (*count)++;
        sentence = strtok(NULL, ".!?");
    }
    free(text_copy);
}

void compute_sentence_scores(Sentence *sentences, int count, char **words, int word_count) {
    for (int i = 0; i < count; i++) {
        for (int j = 0; j < word_count; j++) {
            if (strstr(sentences[i].sentence, words[j]) != NULL) {
                sentences[i].score++;
            }
        }
    }
}

void sort_sentences(Sentence *sentences, int count) {
    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - i - 1; j++) {
            if (sentences[j].score < sentences[j + 1].score) {
                Sentence temp = sentences[j];
                sentences[j] = sentences[j + 1];
                sentences[j + 1] = temp;
            }
        }
    }
}

void print_summary(Sentence *sentences, int count, int num_summary_sentences) {
    printf("Summary:\n");
    for (int i = 0; i < num_summary_sentences && i < count; i++) {
        printf("%s.\n", sentences[i].sentence);
    }
}