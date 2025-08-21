//Code Llama-13B DATASET v1.0 Category: Text Summarizer ; Style: futuristic
/*
 *  Unique C Text Summarizer example program in a futuristic style
 */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_SENTENCES 100
#define MAX_LENGTH 100

typedef struct {
    char sentence[MAX_LENGTH];
    int length;
} Sentence;

void read_input(Sentence sentences[], int *num_sentences) {
    char input[MAX_LENGTH];
    int i = 0;
    while (i < MAX_SENTENCES && fgets(input, MAX_LENGTH, stdin) != NULL) {
        strcpy(sentences[i].sentence, input);
        sentences[i].length = strlen(input);
        i++;
    }
    *num_sentences = i;
}

void summarize(Sentence sentences[], int num_sentences, int max_length) {
    int i, j;
    int word_count = 0;
    int sentence_count = 0;
    char summary[MAX_LENGTH];
    for (i = 0; i < num_sentences; i++) {
        word_count += sentences[i].length;
        if (word_count > max_length) {
            break;
        }
        sentence_count++;
    }
    for (j = 0; j < sentence_count; j++) {
        strcat(summary, sentences[j].sentence);
    }
    printf("%s", summary);
}

int main() {
    Sentence sentences[MAX_SENTENCES];
    int num_sentences;
    int max_length = 25;
    read_input(sentences, &num_sentences);
    summarize(sentences, num_sentences, max_length);
    return 0;
}