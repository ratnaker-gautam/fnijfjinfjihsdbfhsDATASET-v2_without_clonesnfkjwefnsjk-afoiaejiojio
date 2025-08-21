//Falcon-180B DATASET v1.0 Category: Text Summarizer ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SENTENCE_LENGTH 1000
#define MAX_SENTENCES 1000
#define SUMMARY_LENGTH 200

typedef struct {
    char text[MAX_SENTENCE_LENGTH];
    int length;
} Sentence;

typedef struct {
    Sentence sentences[MAX_SENTENCES];
    int num_sentences;
} Document;

void add_sentence(Document *doc, char *sentence) {
    if (doc->num_sentences >= MAX_SENTENCES) {
        printf("Error: Document has reached maximum number of sentences.\n");
        return;
    }
    doc->sentences[doc->num_sentences].length = strlen(sentence);
    strcpy(doc->sentences[doc->num_sentences].text, sentence);
    doc->num_sentences++;
}

void print_sentence(Sentence sentence) {
    printf("%s\n", sentence.text);
}

void print_document(Document doc) {
    for (int i = 0; i < doc.num_sentences; i++) {
        print_sentence(doc.sentences[i]);
    }
}

void generate_summary(Document doc, char *summary) {
    int i = 0;
    int num_words = 0;
    for (int j = 0; j < doc.num_sentences; j++) {
        Sentence sentence = doc.sentences[j];
        int k = 0;
        while (k < sentence.length && num_words < SUMMARY_LENGTH) {
            if (!isspace(sentence.text[k])) {
                summary[i++] = sentence.text[k++];
                num_words++;
            } else {
                k++;
            }
        }
        if (num_words >= SUMMARY_LENGTH) {
            summary[i] = '\0';
            break;
        }
    }
}

int main() {
    Document doc;
    doc.num_sentences = 0;
    char sentence[MAX_SENTENCE_LENGTH];
    while (fgets(sentence, MAX_SENTENCE_LENGTH, stdin)!= NULL) {
        add_sentence(&doc, sentence);
    }
    char summary[SUMMARY_LENGTH];
    generate_summary(doc, summary);
    printf("Summary:\n%s\n", summary);
    return 0;
}