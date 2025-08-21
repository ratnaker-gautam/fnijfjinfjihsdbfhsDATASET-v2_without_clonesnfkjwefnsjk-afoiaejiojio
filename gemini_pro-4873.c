//GEMINI-pro DATASET v1.0 Category: Text Summarizer ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SENTENCES 100
#define MAX_WORDS 100

typedef struct {
    char *word;
    int count;
} Word;

typedef struct {
    char *sentence;
    int length;
    Word words[MAX_WORDS];
    int num_words;
} Sentence;

typedef struct {
    Sentence sentences[MAX_SENTENCES];
    int num_sentences;
} Text;

Text text;

void add_sentence(char *sentence) {
    if (text.num_sentences == MAX_SENTENCES) {
        return;
    }

    text.sentences[text.num_sentences].sentence = strdup(sentence);
    text.sentences[text.num_sentences].length = strlen(sentence);

    char *word = strtok(sentence, " ");
    while (word != NULL) {
        int found = 0;
        for (int i = 0; i < text.sentences[text.num_sentences].num_words; i++) {
            if (strcmp(text.sentences[text.num_sentences].words[i].word, word) == 0) {
                text.sentences[text.num_sentences].words[i].count++;
                found = 1;
                break;
            }
        }

        if (!found) {
            text.sentences[text.num_sentences].words[text.sentences[text.num_sentences].num_words].word = strdup(word);
            text.sentences[text.num_sentences].words[text.sentences[text.num_sentences].num_words].count = 1;
            text.sentences[text.num_sentences].num_words++;
        }

        word = strtok(NULL, " ");
    }

    text.num_sentences++;
}

void print_summary() {
    for (int i = 0; i < text.num_sentences; i++) {
        printf("%s\n", text.sentences[i].sentence);
    }
}

int main() {
    char *text = "This is a sample text. This is a sample text. This is a sample text. This is a sample text. This is a sample text. This is a sample text. This is a sample text. This is a sample text. This is a sample text. This is a sample text. This is a sample text. This is a sample text. This is a sample text. This is a sample text. This is a sample text. This is a sample text. This is a sample text. This is a sample text. This is a sample text. This is a sample text. This is a sample text. This is a sample text. This is a sample text. This is a sample text. This is a sample text. This is a sample text. This is a sample text. This is a sample text. This is a sample text. This is a sample text. This is a sample text. This is a sample text. This is a sample text. This is a sample text. This is a sample text. This is a sample text. This is a sample text. This is a sample text. This is a sample text. This is a sample text. This is a sample text. This is a sample text. This is a sample text. This is a sample text. This is a sample text. This is a sample text. This is a sample text.";

    char *sentences = strtok(text, ".");
    while (sentences != NULL) {
        add_sentence(sentences);
        sentences = strtok(NULL, ".");
    }

    print_summary();

    return 0;
}