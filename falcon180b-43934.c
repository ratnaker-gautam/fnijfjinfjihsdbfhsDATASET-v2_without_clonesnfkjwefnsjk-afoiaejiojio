//Falcon-180B DATASET v1.0 Category: Text Summarizer ; Style: Ada Lovelace
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_SENTENCE_LENGTH 100
#define MAX_WORDS_IN_SENTENCE 10
#define MAX_SUMMARIES 10

typedef struct {
    char sentence[MAX_SENTENCE_LENGTH];
    int num_words;
    char words[MAX_WORDS_IN_SENTENCE][MAX_SENTENCE_LENGTH];
    char summary[MAX_SENTENCE_LENGTH];
} sentence_t;

sentence_t sentences[MAX_SUMMARIES];
int num_sentences = 0;

void add_sentence(char* new_sentence) {
    if (num_sentences >= MAX_SUMMARIES) {
        printf("Error: Maximum number of sentences reached.\n");
        return;
    }

    strcpy(sentences[num_sentences].sentence, new_sentence);
    sentences[num_sentences].num_words = 0;

    char* current_word = strtok(new_sentence, " ");
    while (current_word!= NULL) {
        strcpy(sentences[num_sentences].words[sentences[num_sentences].num_words], current_word);
        sentences[num_sentences].num_words++;

        if (sentences[num_sentences].num_words >= MAX_WORDS_IN_SENTENCE) {
            break;
        }

        current_word = strtok(NULL, " ");
    }

    current_word = strtok(new_sentence, " ");
    strcpy(sentences[num_sentences].summary, current_word);

    num_sentences++;
}

void print_summaries() {
    for (int i = 0; i < num_sentences; i++) {
        printf("Sentence: %s\n", sentences[i].sentence);
        printf("Summary: %s\n", sentences[i].summary);
        printf("\n");
    }
}

int main() {
    add_sentence("The quick brown fox jumps over the lazy dog");
    add_sentence("She sells seashells by the seashore");
    add_sentence("Peter Piper picked a peck of pickled peppers");

    print_summaries();

    return 0;
}