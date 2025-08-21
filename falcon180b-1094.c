//Falcon-180B DATASET v1.0 Category: Text Summarizer ; Style: future-proof
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_SENTENCE_LENGTH 1000
#define MAX_SENTENCES 1000
#define MIN_SENTENCE_LENGTH 10

struct sentence {
    char text[MAX_SENTENCE_LENGTH];
    int length;
};

struct sentence sentences[MAX_SENTENCES];
int num_sentences = 0;

void add_sentence(char* sentence_text) {
    if (num_sentences >= MAX_SENTENCES) {
        printf("Error: maximum number of sentences reached.\n");
        exit(1);
    }

    int length = strlen(sentence_text);
    if (length < MIN_SENTENCE_LENGTH) {
        printf("Warning: sentence is too short (%d characters).\n", length);
        return;
    }

    strcpy(sentences[num_sentences].text, sentence_text);
    sentences[num_sentences].length = length;

    num_sentences++;
}

void print_sentence(int index) {
    if (index >= num_sentences) {
        printf("Error: invalid sentence index.\n");
        exit(1);
    }

    printf("%s\n", sentences[index].text);
}

void summarize_text() {
    int total_length = 0;
    for (int i = 0; i < num_sentences; i++) {
        total_length += sentences[i].length;
    }

    int max_length = total_length / num_sentences;
    int current_length = 0;

    for (int i = 0; i < num_sentences; i++) {
        if (sentences[i].length > max_length) {
            printf("Warning: sentence is too long (%d characters).\n", sentences[i].length);
        }

        current_length += sentences[i].length;
        if (current_length >= max_length) {
            break;
        }
    }
}

int main() {
    add_sentence("The quick brown fox jumps over the lazy dog.");
    add_sentence("The lazy dog is not amused.");
    add_sentence("The quick brown fox doesn't care.");

    summarize_text();

    print_sentence(0);
    print_sentence(1);
    print_sentence(2);

    return 0;
}