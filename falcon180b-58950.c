//Falcon-180B DATASET v1.0 Category: Text Summarizer ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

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
        printf("Error: too many sentences.\n");
        exit(1);
    }
    strcpy(text->sentences[text->num_sentences].sentence, sentence);
    text->sentences[text->num_sentences].length = strlen(sentence);
    text->num_sentences++;
}

void print_sentence(Sentence sentence) {
    printf("%s\n", sentence.sentence);
}

void print_text(Text text) {
    for (int i = 0; i < text.num_sentences; i++) {
        print_sentence(text.sentences[i]);
    }
}

void generate_summary(Text text, char* summary) {
    int num_words = 0;
    int current_sentence = 0;
    char* token = strtok(text.sentences[current_sentence].sentence, " ");
    while (token!= NULL && num_words < SUMMARY_LENGTH) {
        strcat(summary, token);
        strcat(summary, " ");
        num_words++;
        token = strtok(NULL, " ");
    }
}

int main() {
    Text text;
    text.num_sentences = 0;

    add_sentence(&text, "The quick brown fox jumps over the lazy dog.");
    add_sentence(&text, "Sphinx of black quartz, judge my vow.");
    add_sentence(&text, "Pack my box with five dozen liquor jugs.");

    print_text(text);

    char summary[SUMMARY_LENGTH];
    generate_summary(text, summary);
    printf("Summary: %s\n", summary);

    return 0;
}