//Falcon-180B DATASET v1.0 Category: Text Summarizer ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_SENTENCE_LENGTH 1000
#define MAX_SENTENCES 1000
#define MAX_WORDS 10000

typedef struct sentence {
    int length;
    char words[MAX_SENTENCE_LENGTH];
} sentence;

typedef struct text {
    int num_sentences;
    sentence sentences[MAX_SENTENCES];
} text;

void initialize_text(text* t) {
    t->num_sentences = 0;
}

void add_sentence(text* t, char* sentence) {
    if (t->num_sentences == MAX_SENTENCES) {
        printf("Error: Maximum number of sentences reached.\n");
        return;
    }
    int length = strlen(sentence);
    if (length > MAX_SENTENCE_LENGTH) {
        printf("Error: Sentence too long.\n");
        return;
    }
    strcpy(t->sentences[t->num_sentences].words, sentence);
    t->sentences[t->num_sentences].length = length;
    t->num_sentences++;
}

void print_text(text* t) {
    for (int i = 0; i < t->num_sentences; i++) {
        printf("%s\n", t->sentences[i].words);
    }
}

void summarize_text(text* t, int num_words) {
    int total_words = 0;
    for (int i = 0; i < t->num_sentences; i++) {
        total_words += t->sentences[i].length;
    }
    if (total_words <= num_words) {
        print_text(t);
        return;
    }
    int num_sentences_to_keep = (int) ((double) num_words / total_words * t->num_sentences);
    int current_words = 0;
    int num_sentences_kept = 0;
    for (int i = 0; i < t->num_sentences; i++) {
        if (current_words + t->sentences[i].length <= num_words) {
            printf("%s\n", t->sentences[i].words);
            current_words += t->sentences[i].length;
            num_sentences_kept++;
        } else {
            break;
        }
    }
}

int main() {
    text t;
    initialize_text(&t);
    char sentence[MAX_SENTENCE_LENGTH];
    while (fgets(sentence, MAX_SENTENCE_LENGTH, stdin)!= NULL) {
        add_sentence(&t, sentence);
    }
    int num_words;
    printf("Enter the number of words for the summary: ");
    scanf("%d", &num_words);
    summarize_text(&t, num_words);
    return 0;
}