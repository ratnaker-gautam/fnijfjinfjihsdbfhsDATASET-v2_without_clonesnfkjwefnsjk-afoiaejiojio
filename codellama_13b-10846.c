//Code Llama-13B DATASET v1.0 Category: Text Summarizer ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_SENTENCES 100
#define MAX_WORD_LEN 100

typedef struct {
    char word[MAX_WORD_LEN];
    bool is_stop_word;
} Word;

typedef struct {
    Word words[MAX_SENTENCES];
    int num_words;
} Sentence;

int main() {
    Sentence sentences[MAX_SENTENCES];
    int num_sentences = 0;
    char sentence[MAX_WORD_LEN];

    while (fgets(sentence, MAX_WORD_LEN, stdin)) {
        sentences[num_sentences].num_words = 0;

        char* token = strtok(sentence, " ");
        while (token != NULL) {
            strcpy(sentences[num_sentences].words[sentences[num_sentences].num_words].word, token);
            sentences[num_sentences].words[sentences[num_sentences].num_words].is_stop_word = false;
            sentences[num_sentences].num_words++;
            token = strtok(NULL, " ");
        }

        num_sentences++;
    }

    int max_num_words = 0;
    int max_num_stop_words = 0;
    int num_stop_words = 0;
    for (int i = 0; i < num_sentences; i++) {
        if (sentences[i].num_words > max_num_words) {
            max_num_words = sentences[i].num_words;
        }

        for (int j = 0; j < sentences[i].num_words; j++) {
            if (sentences[i].words[j].is_stop_word) {
                num_stop_words++;
            }
        }

        if (num_stop_words > max_num_stop_words) {
            max_num_stop_words = num_stop_words;
        }

        num_stop_words = 0;
    }

    for (int i = 0; i < num_sentences; i++) {
        if (sentences[i].num_words == max_num_words) {
            for (int j = 0; j < sentences[i].num_words; j++) {
                if (sentences[i].words[j].is_stop_word) {
                    printf("%s ", sentences[i].words[j].word);
                }
            }
        }
    }

    for (int i = 0; i < num_sentences; i++) {
        if (sentences[i].num_words == max_num_words) {
            for (int j = 0; j < sentences[i].num_words; j++) {
                if (!sentences[i].words[j].is_stop_word) {
                    printf("%s ", sentences[i].words[j].word);
                }
            }
        }
    }

    return 0;
}