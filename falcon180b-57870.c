//Falcon-180B DATASET v1.0 Category: Text Summarizer ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_SENTENCE_LENGTH 1000
#define MAX_SENTENCES 100

typedef struct {
    char text[MAX_SENTENCE_LENGTH];
    int length;
} Sentence;

typedef struct {
    int num_sentences;
    Sentence sentences[MAX_SENTENCES];
} Text;

void initialize_text(Text *text) {
    text->num_sentences = 0;
}

void add_sentence(Text *text, const char *sentence) {
    if (text->num_sentences >= MAX_SENTENCES) {
        printf("Error: Maximum number of sentences exceeded.\n");
        return;
    }

    int length = strlen(sentence);
    if (length > MAX_SENTENCE_LENGTH) {
        printf("Error: Sentence too long.\n");
        return;
    }

    strcpy(text->sentences[text->num_sentences].text, sentence);
    text->sentences[text->num_sentences].length = length;
    text->num_sentences++;
}

void print_sentence(const Sentence *sentence) {
    printf("%s (%d characters)\n", sentence->text, sentence->length);
}

void print_text(const Text *text) {
    for (int i = 0; i < text->num_sentences; i++) {
        print_sentence(&text->sentences[i]);
    }
}

int main() {
    Text text;
    initialize_text(&text);

    char sentence[MAX_SENTENCE_LENGTH];
    while (fgets(sentence, MAX_SENTENCE_LENGTH, stdin)!= NULL) {
        add_sentence(&text, sentence);
    }

    print_text(&text);

    return 0;
}