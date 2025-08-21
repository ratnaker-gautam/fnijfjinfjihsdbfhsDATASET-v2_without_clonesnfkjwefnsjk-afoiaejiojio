//Falcon-180B DATASET v1.0 Category: Text Summarizer ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SENTENCE_LENGTH 100
#define MAX_SENTENCES 1000
#define MAX_WORDS 10000

typedef struct sentence {
    char text[MAX_SENTENCE_LENGTH];
    int length;
} Sentence;

typedef struct summary {
    Sentence sentences[MAX_SENTENCES];
    int num_sentences;
} Summary;

void add_sentence(Summary* summary, char* sentence_text) {
    if (summary->num_sentences >= MAX_SENTENCES) {
        printf("Error: Maximum number of sentences reached.\n");
        return;
    }

    Sentence sentence;
    strncpy(sentence.text, sentence_text, MAX_SENTENCE_LENGTH);
    sentence.length = strlen(sentence_text);

    summary->sentences[summary->num_sentences] = sentence;
    summary->num_sentences++;
}

void generate_summary(Summary* summary, int max_words) {
    if (summary->num_sentences == 0) {
        printf("Error: No sentences to summarize.\n");
        return;
    }

    int total_words = 0;
    for (int i = 0; i < summary->num_sentences; i++) {
        total_words += summary->sentences[i].length;
    }

    if (total_words <= max_words) {
        printf("Summary: %s\n", summary->sentences[0].text);
    } else {
        int words_to_remove = total_words - max_words;
        int current_word_count = 0;

        for (int i = 0; i < summary->num_sentences; i++) {
            if (current_word_count >= words_to_remove) {
                printf("%s ", summary->sentences[i].text);
                current_word_count += summary->sentences[i].length;
            }
        }

        printf("\n");
    }
}

int main() {
    Summary summary;
    memset(&summary, 0, sizeof(Summary));

    char input_text[MAX_SENTENCE_LENGTH];
    while (fgets(input_text, MAX_SENTENCE_LENGTH, stdin)!= NULL) {
        add_sentence(&summary, input_text);
    }

    int max_words;
    printf("Enter maximum number of words for summary: ");
    scanf("%d", &max_words);

    generate_summary(&summary, max_words);

    return 0;
}