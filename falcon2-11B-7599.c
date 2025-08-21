//Falcon2-11B DATASET v1.0 Category: Text Summarizer ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

typedef struct {
    int frequency;
    char *word;
} WordFrequency;

void build_inverted_index(char *text, WordFrequency *word_freq, int num_words) {
    int i, j;
    for (i = 0; i < num_words; i++) {
        word_freq[i].frequency = 0;
        word_freq[i].word = "";
    }
    for (i = 0; i < strlen(text); i++) {
        for (j = 0; j < num_words; j++) {
            if (text[i] == word_freq[j].word[0]) {
                word_freq[j].frequency++;
            }
        }
    }
}

int main() {
    char text[] = "Lorem ipsum dolor sit amet, consectetur adipiscing elit. Sed do eiusmod tempor incididunt ut labore et dolore magna aliqua.";
    int num_words = 100;
    WordFrequency *word_freq = (WordFrequency *)malloc(num_words * sizeof(WordFrequency));
    build_inverted_index(text, word_freq, num_words);
    int num_sentences = 0;
    int num_words_sentence = 0;
    int num_words_summary = 0;
    int i, j, k;
    int *sentence_freq = (int *)malloc(num_words * sizeof(int));
    int *word_rank = (int *)malloc(num_words * sizeof(int));
    int *summary_rank = (int *)malloc(num_words * sizeof(int));
    for (i = 0; i < num_words; i++) {
        sentence_freq[i] = 0;
        word_rank[i] = 0;
        summary_rank[i] = 0;
    }
    for (i = 0; i < strlen(text); i++) {
        for (j = 0; j < num_words; j++) {
            if (text[i] == word_freq[j].word[0]) {
                sentence_freq[j]++;
            }
        }
    }
    for (i = 0; i < num_words; i++) {
        word_rank[i] = sentence_freq[i];
    }
    for (i = 0; i < num_words; i++) {
        for (j = i + 1; j < num_words; j++) {
            if (word_rank[i] < word_rank[j]) {
                int temp = word_rank[i];
                word_rank[i] = word_rank[j];
                word_rank[j] = temp;
            }
        }
    }
    for (i = 0; i < num_words; i++) {
        summary_rank[i] = 0;
        for (j = i + 1; j < num_words; j++) {
            if (word_rank[i] > word_rank[j]) {
                int temp = summary_rank[i];
                summary_rank[i] = summary_rank[j];
                summary_rank[j] = temp;
            }
        }
    }
    for (i = 0; i < num_words; i++) {
        if (word_rank[i] > num_words_sentence && summary_rank[i] > num_words_summary) {
            num_words_summary++;
            summary_rank[num_words_summary] = i;
            num_words_sentence++;
            sentence_freq[num_words_sentence] = i;
        }
    }
    for (i = 0; i < num_words_summary; i++) {
        printf("%d: %s\n", i, word_freq[summary_rank[i]].word);
    }
    free(word_freq);
    free(sentence_freq);
    free(word_rank);
    free(summary_rank);
    return 0;
}