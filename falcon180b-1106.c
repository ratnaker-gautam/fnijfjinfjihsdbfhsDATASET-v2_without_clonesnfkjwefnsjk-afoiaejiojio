//Falcon-180B DATASET v1.0 Category: Text Summarizer ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SENTENCE_LENGTH 100
#define MAX_SENTENCES 1000
#define MIN_SENTENCE_LENGTH 5

typedef struct {
    char sentence[MAX_SENTENCE_LENGTH];
    int length;
} Sentence;

int get_sentence(char *input, Sentence *sentence) {
    int i = 0;
    while (!isspace(input[i])) {
        if (i >= MAX_SENTENCE_LENGTH) {
            printf("Error: sentence too long.\n");
            return 0;
        }
        sentence->sentence[i] = tolower(input[i]);
        i++;
    }
    sentence->length = i;
    if (i < MIN_SENTENCE_LENGTH) {
        printf("Error: sentence too short.\n");
        return 0;
    }
    return 1;
}

int compare_sentences(Sentence *a, Sentence *b) {
    int i = 0;
    while (a->sentence[i] == b->sentence[i]) {
        i++;
        if (i >= a->length || i >= b->length) {
            return 1;
        }
    }
    return 0;
}

void print_sentence(Sentence sentence) {
    printf("%s\n", sentence.sentence);
}

int main() {
    Sentence sentences[MAX_SENTENCES];
    int num_sentences = 0;
    char input[MAX_SENTENCE_LENGTH];

    printf("Enter sentences (type 'done' when finished):\n");
    while (fgets(input, MAX_SENTENCE_LENGTH, stdin)!= NULL) {
        if (strcmp(input, "done") == 0) {
            break;
        }
        if (get_sentence(input, &sentences[num_sentences]) == 0) {
            continue;
        }
        num_sentences++;
    }

    if (num_sentences == 0) {
        printf("Error: no valid sentences entered.\n");
        return 1;
    }

    qsort(sentences, num_sentences, sizeof(Sentence), compare_sentences);

    for (int i = 0; i < num_sentences; i++) {
        print_sentence(sentences[i]);
    }

    return 0;
}