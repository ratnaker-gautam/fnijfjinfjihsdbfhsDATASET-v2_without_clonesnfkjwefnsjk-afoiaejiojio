//Falcon-180B DATASET v1.0 Category: Text Summarizer ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SENTENCE_LENGTH 1000
#define MAX_SENTENCES 1000

typedef struct {
    char sentence[MAX_SENTENCE_LENGTH];
    int length;
} Sentence;

void read_sentences(Sentence sentences[], int num_sentences) {
    for (int i = 0; i < num_sentences; i++) {
        printf("Enter sentence %d: ", i + 1);
        fgets(sentences[i].sentence, MAX_SENTENCE_LENGTH, stdin);
        sentences[i].length = strlen(sentences[i].sentence);
    }
}

void sort_sentences(Sentence sentences[], int num_sentences) {
    for (int i = 0; i < num_sentences - 1; i++) {
        for (int j = i + 1; j < num_sentences; j++) {
            if (sentences[i].length > sentences[j].length) {
                Sentence temp = sentences[i];
                sentences[i] = sentences[j];
                sentences[j] = temp;
            }
        }
    }
}

void print_sentences(Sentence sentences[], int num_sentences) {
    for (int i = 0; i < num_sentences; i++) {
        printf("%s\n", sentences[i].sentence);
    }
}

int main() {
    int num_sentences;
    printf("Enter number of sentences: ");
    scanf("%d", &num_sentences);

    Sentence sentences[num_sentences];
    read_sentences(sentences, num_sentences);

    sort_sentences(sentences, num_sentences);

    printf("Sorted sentences:\n");
    print_sentences(sentences, num_sentences);

    return 0;
}