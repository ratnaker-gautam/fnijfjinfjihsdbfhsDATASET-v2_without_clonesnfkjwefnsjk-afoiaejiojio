//Falcon-180B DATASET v1.0 Category: Text Summarizer ; Style: accurate
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_SENTENCE_LENGTH 100
#define MAX_SENTENCES 100
#define MAX_WORDS 100

struct sentence {
    char text[MAX_SENTENCE_LENGTH];
    int length;
};

struct summary {
    int num_sentences;
    struct sentence sentences[MAX_SENTENCES];
};

int compare_sentences(const void *a, const void *b) {
    struct sentence *sentence_a = (struct sentence *) a;
    struct sentence *sentence_b = (struct sentence *) b;

    return strcmp(sentence_a->text, sentence_b->text);
}

void generate_summary(char *input_text, struct summary *summary) {
    char *sentence_start = strtok(input_text, ".");
    char *word_start = strtok(sentence_start, " ");

    int sentence_index = 0;
    while (word_start!= NULL) {
        if (sentence_index >= MAX_SENTENCES) {
            break;
        }

        struct sentence sentence;
        strncpy(sentence.text, sentence_start, MAX_SENTENCE_LENGTH);
        sentence.length = strlen(sentence_start);

        sentence_start = strtok(NULL, ".");

        if (sentence_index == 0) {
            strncpy(summary->sentences[sentence_index].text, sentence_start, MAX_SENTENCE_LENGTH);
            summary->sentences[sentence_index].length = strlen(sentence_start);
        } else {
            qsort(summary->sentences, sentence_index, sizeof(struct sentence), compare_sentences);
            strncpy(summary->sentences[sentence_index].text, sentence_start, MAX_SENTENCE_LENGTH);
            summary->sentences[sentence_index].length = strlen(sentence_start);
        }

        sentence_index++;
    }

    summary->num_sentences = sentence_index;
}

void print_summary(struct summary summary) {
    printf("Summary:\n");
    for (int i = 0; i < summary.num_sentences; i++) {
        printf("%s\n", summary.sentences[i].text);
    }
}

int main() {
    char input_text[1000];

    printf("Enter input text:\n");
    fgets(input_text, sizeof(input_text), stdin);

    struct summary summary;
    generate_summary(input_text, &summary);

    print_summary(summary);

    return 0;
}