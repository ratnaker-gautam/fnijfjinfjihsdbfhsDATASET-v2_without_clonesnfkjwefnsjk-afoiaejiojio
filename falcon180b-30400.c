//Falcon-180B DATASET v1.0 Category: Text Summarizer ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SENTENCE_LENGTH 1000
#define MAX_SENTENCES 1000
#define MIN_SENTENCE_LENGTH 5

typedef struct sentence {
    char text[MAX_SENTENCE_LENGTH];
    int length;
} sentence_t;

sentence_t sentences[MAX_SENTENCES];
int num_sentences;

void add_sentence(char* text) {
    if (num_sentences >= MAX_SENTENCES) {
        printf("Error: Too many sentences.\n");
        exit(1);
    }

    int length = strlen(text);
    if (length < MIN_SENTENCE_LENGTH) {
        printf("Error: Sentence too short.\n");
        exit(1);
    }

    strcpy(sentences[num_sentences].text, text);
    sentences[num_sentences].length = length;
    num_sentences++;
}

void print_sentences() {
    for (int i = 0; i < num_sentences; i++) {
        printf("%s\n", sentences[i].text);
    }
}

void summarize_sentences(int max_length) {
    if (num_sentences == 0) {
        printf("No sentences to summarize.\n");
        return;
    }

    int total_length = 0;
    for (int i = 0; i < num_sentences; i++) {
        total_length += sentences[i].length;
    }

    int num_summarized_sentences = 0;
    for (int i = 0; i < num_sentences; i++) {
        if (total_length + sentences[i].length <= max_length) {
            printf("%s ", sentences[i].text);
            total_length += sentences[i].length;
            num_summarized_sentences++;
        } else {
            break;
        }
    }

    printf("\n");
}

int main() {
    add_sentence("The quick brown fox jumps over the lazy dog.");
    add_sentence("The lazy dog sleeps all day.");
    add_sentence("The quick brown fox is very active.");

    print_sentences();

    summarize_sentences(50);

    return 0;
}