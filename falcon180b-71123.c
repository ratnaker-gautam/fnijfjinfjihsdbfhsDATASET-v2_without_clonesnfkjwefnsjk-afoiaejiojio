//Falcon-180B DATASET v1.0 Category: Text Summarizer ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SENTENCE_LEN 100
#define MAX_SENTENCE_NUM 1000
#define SUMMARY_LENGTH_PERCENTAGE 50

typedef struct {
    char sentence[MAX_SENTENCE_LEN];
    int length;
} Sentence;

typedef struct {
    Sentence sentences[MAX_SENTENCE_NUM];
    int num_sentences;
} Text;

void add_sentence(Text* text, char* sentence) {
    if (text->num_sentences >= MAX_SENTENCE_NUM) {
        printf("Error: Maximum number of sentences reached.\n");
        return;
    }

    int length = strlen(sentence);
    if (length >= MAX_SENTENCE_LEN) {
        printf("Error: Sentence too long.\n");
        return;
    }

    strcpy(text->sentences[text->num_sentences].sentence, sentence);
    text->sentences[text->num_sentences].length = length;
    text->num_sentences++;
}

void print_sentences(Text text) {
    for (int i = 0; i < text.num_sentences; i++) {
        printf("%s (%d characters)\n", text.sentences[i].sentence, text.sentences[i].length);
    }
}

void generate_summary(Text text, int summary_length) {
    int total_length = 0;
    for (int i = 0; i < text.num_sentences; i++) {
        total_length += text.sentences[i].length;
    }

    int num_sentences_in_summary = (int) (summary_length / (double) total_length * text.num_sentences);
    int current_summary_length = 0;

    for (int i = 0; i < text.num_sentences; i++) {
        if (current_summary_length >= summary_length) {
            break;
        }

        printf("%s ", text.sentences[i].sentence);
        current_summary_length += text.sentences[i].length;
    }

    printf("\n");
}

int main() {
    Text text;
    text.num_sentences = 0;

    char sentence[MAX_SENTENCE_LEN];
    while (fgets(sentence, MAX_SENTENCE_LEN, stdin)!= NULL) {
        add_sentence(&text, sentence);
    }

    int summary_length = (int) (SUMMARY_LENGTH_PERCENTAGE / 100.0 * text.num_sentences * text.sentences[0].length);
    generate_summary(text, summary_length);

    return 0;
}