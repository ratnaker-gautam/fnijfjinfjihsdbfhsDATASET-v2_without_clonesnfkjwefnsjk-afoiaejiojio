//Falcon-180B DATASET v1.0 Category: Text Summarizer ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <locale.h>

#define MAX_SENTENCE_LENGTH 100
#define MAX_SENTENCES 1000
#define MIN_SENTENCE_LENGTH 5

typedef struct {
    char *text;
    int length;
} Sentence;

Sentence sentences[MAX_SENTENCES];
int num_sentences = 0;

void add_sentence(char *text) {
    if (num_sentences >= MAX_SENTENCES) {
        printf("Error: too many sentences.\n");
        exit(1);
    }
    sentences[num_sentences].text = malloc(strlen(text) + 1);
    strcpy(sentences[num_sentences].text, text);
    sentences[num_sentences].length = strlen(text);
    num_sentences++;
}

void print_sentences() {
    for (int i = 0; i < num_sentences; i++) {
        printf("%s\n", sentences[i].text);
    }
}

int main() {
    setlocale(LC_ALL, "");

    char input_text[100000];
    fgets(input_text, sizeof(input_text), stdin);

    char *token = strtok(input_text, ",.?!;:");
    while (token!= NULL) {
        if (strlen(token) >= MIN_SENTENCE_LENGTH) {
            add_sentence(token);
        }
        token = strtok(NULL, ",.?!;:");
    }

    int total_words = 0;
    for (int i = 0; i < num_sentences; i++) {
        total_words += sentences[i].length;
    }

    printf("Total words: %d\n", total_words);
    printf("Average words per sentence: %.2f\n", (float) total_words / num_sentences);

    return 0;
}