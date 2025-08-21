//Falcon-180B DATASET v1.0 Category: Text Summarizer ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SENTENCE_LENGTH 1000
#define MAX_SENTENCES 1000
#define SUMMARY_LENGTH 100

typedef struct {
    char sentence[MAX_SENTENCE_LENGTH];
    int length;
} Sentence;

typedef struct {
    Sentence sentences[MAX_SENTENCES];
    int num_sentences;
} Text;

void add_sentence(Text* text, char* sentence) {
    if (text->num_sentences >= MAX_SENTENCES) {
        printf("Error: maximum number of sentences reached.\n");
        return;
    }

    strcpy(text->sentences[text->num_sentences].sentence, sentence);
    text->sentences[text->num_sentences].length = strlen(sentence);
    text->num_sentences++;
}

void summarize_text(Text* text, char* summary) {
    int total_length = 0;
    int num_sentences_in_summary = 0;

    for (int i = 0; i < text->num_sentences; i++) {
        total_length += text->sentences[i].length;

        if (total_length > SUMMARY_LENGTH) {
            break;
        }

        strcat(summary, text->sentences[i].sentence);
        num_sentences_in_summary++;
    }

    if (num_sentences_in_summary == 0) {
        strcpy(summary, "No sentences found.");
    } else if (num_sentences_in_summary == 1) {
        strcpy(summary, text->sentences[0].sentence);
    }
}

int main() {
    Text text;
    text.num_sentences = 0;

    char sentence[MAX_SENTENCE_LENGTH];
    while (fgets(sentence, MAX_SENTENCE_LENGTH, stdin)!= NULL) {
        add_sentence(&text, sentence);
    }

    char summary[SUMMARY_LENGTH];
    summarize_text(&text, summary);

    printf("Summary:\n%s\n", summary);

    return 0;
}