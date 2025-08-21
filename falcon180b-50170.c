//Falcon-180B DATASET v1.0 Category: Text Summarizer ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_SENTENCE_LEN 100
#define MAX_SENTENCES 1000

typedef struct {
    char text[MAX_SENTENCE_LEN];
    int length;
} Sentence;

typedef struct {
    Sentence sentences[MAX_SENTENCES];
    int num_sentences;
} Document;

void add_sentence(Document* doc, const char* sentence) {
    if (doc->num_sentences >= MAX_SENTENCES) {
        printf("Error: Maximum number of sentences reached.\n");
        return;
    }

    Sentence new_sentence;
    strcpy(new_sentence.text, sentence);
    new_sentence.length = strlen(new_sentence.text);

    doc->sentences[doc->num_sentences] = new_sentence;
    doc->num_sentences++;
}

void remove_sentence(Document* doc, int index) {
    if (index < 0 || index >= doc->num_sentences) {
        printf("Error: Invalid sentence index.\n");
        return;
    }

    for (int i = index; i < doc->num_sentences - 1; i++) {
        doc->sentences[i] = doc->sentences[i + 1];
    }

    doc->num_sentences--;
}

void print_document(Document* doc) {
    for (int i = 0; i < doc->num_sentences; i++) {
        printf("%s\n", doc->sentences[i].text);
    }
}

int main() {
    Document doc;
    doc.num_sentences = 0;

    add_sentence(&doc, "The quick brown fox jumps over the lazy dog.");
    add_sentence(&doc, "She sells seashells by the seashore.");
    add_sentence(&doc, "Peter Piper picked a peck of pickled peppers.");

    print_document(&doc);

    remove_sentence(&doc, 1);

    print_document(&doc);

    return 0;
}