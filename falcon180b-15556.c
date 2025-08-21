//Falcon-180B DATASET v1.0 Category: Text Summarizer ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SENTENCE_LENGTH 100
#define MAX_DOCUMENT_LENGTH 1000
#define MAX_SENTENCES_PER_DOCUMENT 100

typedef struct {
    char text[MAX_SENTENCE_LENGTH];
    int length;
} Sentence;

typedef struct {
    Sentence sentences[MAX_SENTENCES_PER_DOCUMENT];
    int num_sentences;
} Document;

void initialize_document(Document *doc) {
    doc->num_sentences = 0;
}

void add_sentence(Document *doc, const char *sentence) {
    if (doc->num_sentences >= MAX_SENTENCES_PER_DOCUMENT) {
        printf("Error: Document has reached maximum number of sentences.\n");
        return;
    }

    Sentence new_sentence;
    strncpy(new_sentence.text, sentence, MAX_SENTENCE_LENGTH);
    new_sentence.length = strlen(new_sentence.text);

    doc->sentences[doc->num_sentences++] = new_sentence;
}

void print_document(const Document *doc) {
    for (int i = 0; i < doc->num_sentences; i++) {
        printf("%s\n", doc->sentences[i].text);
    }
}

int main() {
    Document doc;
    initialize_document(&doc);

    add_sentence(&doc, "The quick brown fox jumps over the lazy dog.");
    add_sentence(&doc, "The dog wakes up and chases the fox.");

    print_document(&doc);

    return 0;
}