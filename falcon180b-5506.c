//Falcon-180B DATASET v1.0 Category: Text Summarizer ; Style: retro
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

void add_sentence(Text *text, const char *sentence) {
    if (text->num_sentences >= MAX_SENTENCES) {
        printf("Error: Maximum number of sentences reached.\n");
        return;
    }

    int length = strlen(sentence);
    if (length >= MAX_SENTENCE_LENGTH) {
        printf("Error: Sentence is too long.\n");
        return;
    }

    strcpy(text->sentences[text->num_sentences].sentence, sentence);
    text->sentences[text->num_sentences].length = length;

    text->num_sentences++;
}

void generate_summary(Text *text, char *summary) {
    int total_length = 0;
    int num_sentences = 0;

    for (int i = 0; i < text->num_sentences; i++) {
        total_length += text->sentences[i].length;

        if (total_length > SUMMARY_LENGTH) {
            break;
        }

        strcat(summary, text->sentences[i].sentence);
        strcat(summary, " ");

        num_sentences++;
    }

    if (num_sentences > 0) {
        summary[strlen(summary) - 1] = '\0';
    } else {
        strcpy(summary, "No sentences found.");
    }
}

int main() {
    Text text;
    text.num_sentences = 0;

    char input[MAX_SENTENCE_LENGTH];
    while (fgets(input, MAX_SENTENCE_LENGTH, stdin)!= NULL) {
        add_sentence(&text, input);
    }

    char summary[SUMMARY_LENGTH];
    generate_summary(&text, summary);

    printf("Summary:\n%s\n", summary);

    return 0;
}