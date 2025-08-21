//Falcon-180B DATASET v1.0 Category: Text Summarizer ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SENTENCE_LENGTH 100
#define MAX_SENTENCES 1000
#define MIN_SENTENCE_LENGTH 5

typedef struct {
    char text[MAX_SENTENCE_LENGTH];
    int length;
} Sentence;

void add_sentence(Sentence sentences[], int num_sentences, char* new_sentence) {
    if (num_sentences >= MAX_SENTENCES) {
        printf("Error: Too many sentences.\n");
        exit(1);
    }
    strcpy(sentences[num_sentences].text, new_sentence);
    sentences[num_sentences].length = strlen(new_sentence);
    num_sentences++;
}

int compare_sentences(const void* a, const void* b) {
    Sentence* sentence_a = (Sentence*)a;
    Sentence* sentence_b = (Sentence*)b;
    return strcmp(sentence_a->text, sentence_b->text);
}

void print_sentences(Sentence sentences[], int num_sentences) {
    for (int i = 0; i < num_sentences; i++) {
        printf("%s\n", sentences[i].text);
    }
}

int main() {
    Sentence sentences[MAX_SENTENCES];
    int num_sentences = 0;

    char input_text[MAX_SENTENCE_LENGTH];
    printf("Enter some text:\n");
    fgets(input_text, MAX_SENTENCE_LENGTH, stdin);

    char* token = strtok(input_text, ",.?!;:");
    while (token!= NULL) {
        if (strlen(token) >= MIN_SENTENCE_LENGTH) {
            add_sentence(sentences, num_sentences, token);
        }
        token = strtok(NULL, ",.?!;:");
    }

    qsort(sentences, num_sentences, sizeof(Sentence), compare_sentences);

    print_sentences(sentences, num_sentences);

    return 0;
}