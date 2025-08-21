//Falcon-180B DATASET v1.0 Category: Text Summarizer ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SENTENCE_LENGTH 1000
#define MAX_SENTENCES 1000
#define MIN_SENTENCE_LENGTH 5

typedef struct {
    char text[MAX_SENTENCE_LENGTH];
    int length;
} Sentence;

typedef struct {
    Sentence sentences[MAX_SENTENCES];
    int num_sentences;
} Text;

void add_sentence(Text* text, const char* sentence) {
    int length = strlen(sentence);
    if (length >= MIN_SENTENCE_LENGTH) {
        if (text->num_sentences >= MAX_SENTENCES) {
            printf("Error: Maximum number of sentences reached.\n");
            return;
        }
        strcpy(text->sentences[text->num_sentences].text, sentence);
        text->sentences[text->num_sentences].length = length;
        text->num_sentences++;
    } else {
        printf("Error: Sentence too short.\n");
    }
}

void print_sentences(Text text) {
    for (int i = 0; i < text.num_sentences; i++) {
        printf("%s\n", text.sentences[i].text);
    }
}

void summarize_text(Text text, int max_summary_length) {
    int total_sentence_length = 0;
    for (int i = 0; i < text.num_sentences; i++) {
        total_sentence_length += text.sentences[i].length;
    }
    int summary_length = (int) (total_sentence_length * 0.1);
    if (summary_length > max_summary_length) {
        summary_length = max_summary_length;
    }
    printf("Summary:\n");
    for (int i = 0; i < text.num_sentences; i++) {
        if (total_sentence_length - text.sentences[i].length <= summary_length) {
            printf("%s\n", text.sentences[i].text);
        }
    }
}

int main() {
    Text text = { 0 };
    char sentence[MAX_SENTENCE_LENGTH];
    printf("Enter sentences (type 'done' when finished):\n");
    while (fgets(sentence, MAX_SENTENCE_LENGTH, stdin)!= NULL) {
        if (strcmp(sentence, "done") == 0) {
            break;
        }
        add_sentence(&text, sentence);
    }
    summarize_text(text, 100);
    print_sentences(text);
    return 0;
}