//Falcon-180B DATASET v1.0 Category: Text Summarizer ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SENTENCE_LENGTH 1024
#define MAX_SENTENCES 1000
#define SUMMARY_LENGTH 100

typedef struct {
    char text[MAX_SENTENCE_LENGTH];
    int length;
} Sentence;

typedef struct {
    Sentence sentences[MAX_SENTENCES];
    int num_sentences;
} Document;

void add_sentence(Document* doc, const char* sentence) {
    if (doc->num_sentences >= MAX_SENTENCES) {
        printf("Error: document has too many sentences.\n");
        return;
    }

    Sentence new_sentence;
    strncpy(new_sentence.text, sentence, MAX_SENTENCE_LENGTH);
    new_sentence.length = strlen(new_sentence.text);

    doc->sentences[doc->num_sentences] = new_sentence;
    doc->num_sentences++;
}

void generate_summary(Document* doc, char* summary) {
    int total_sentence_length = 0;
    int num_key_sentences = 0;

    for (int i = 0; i < doc->num_sentences; i++) {
        total_sentence_length += doc->sentences[i].length;

        if (num_key_sentences >= MAX_SENTENCES / 2) {
            break;
        }

        if (doc->sentences[i].length > SUMMARY_LENGTH) {
            continue;
        }

        strncat(summary, doc->sentences[i].text, SUMMARY_LENGTH - strlen(summary) - 1);
        num_key_sentences++;
    }

    summary[SUMMARY_LENGTH - 1] = '\0';
}

int main() {
    Document doc;
    doc.num_sentences = 0;

    char input_text[MAX_SENTENCE_LENGTH];
    while (fgets(input_text, MAX_SENTENCE_LENGTH, stdin)!= NULL) {
        char* sentence = strtok(input_text, ".");
        while (sentence!= NULL) {
            add_sentence(&doc, sentence);
            sentence = strtok(NULL, ".");
        }
    }

    char summary[SUMMARY_LENGTH];
    generate_summary(&doc, summary);

    printf("Summary: %s\n", summary);

    return 0;
}