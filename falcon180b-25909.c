//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_SENTENCES 1000

typedef struct {
    char *sentence;
    int length;
} Sentence;

Sentence sentences[MAX_SENTENCES];
int num_sentences;

void add_sentence(char *sentence) {
    if (num_sentences >= MAX_SENTENCES) {
        printf("Error: maximum number of sentences reached\n");
        return;
    }
    sentences[num_sentences].sentence = strdup(sentence);
    sentences[num_sentences].length = strlen(sentence);
    num_sentences++;
}

int compare_sentences(const void *a, const void *b) {
    Sentence *sentence_a = (Sentence *) a;
    Sentence *sentence_b = (Sentence *) b;
    return strcmp(sentence_a->sentence, sentence_b->sentence);
}

void print_sentences() {
    qsort(sentences, num_sentences, sizeof(Sentence), compare_sentences);
    for (int i = 0; i < num_sentences; i++) {
        printf("%s (%d characters)\n", sentences[i].sentence, sentences[i].length);
    }
}

int main() {
    srand(time(NULL));
    num_sentences = 0;
    char buffer[1024];
    while (fgets(buffer, sizeof(buffer), stdin)!= NULL) {
        add_sentence(buffer);
        if (num_sentences >= MAX_SENTENCES) {
            break;
        }
    }
    print_sentences();
    return 0;
}