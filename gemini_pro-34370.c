//GEMINI-pro DATASET v1.0 Category: Text Summarizer ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SENTENCES 100
#define MAX_WORDS 100

struct Sentence {
    char words[MAX_WORDS][100];
    int num_words;
};

struct Text {
    struct Sentence sentences[MAX_SENTENCES];
    int num_sentences;
};

void read_text(struct Text *text) {
    char input[1000];
    while (fgets(input, 1000, stdin)) {
        struct Sentence sentence;
        sentence.num_words = 0;
        char *word = strtok(input, " ");
        while (word) {
            strcpy(sentence.words[sentence.num_words++], word);
            word = strtok(NULL, " ");
        }
        text->sentences[text->num_sentences++] = sentence;
    }
}

void print_text(struct Text *text) {
    for (int i = 0; i < text->num_sentences; i++) {
        for (int j = 0; j < text->sentences[i].num_words; j++) {
            printf("%s ", text->sentences[i].words[j]);
        }
        printf("\n");
    }
}

void summarize_text(struct Text *text) {
    // TODO: Implement text summarization algorithm
}

int main() {
    struct Text text;
    read_text(&text);
    print_text(&text);
    summarize_text(&text);
    return 0;
}