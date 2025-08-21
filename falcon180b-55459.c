//Falcon-180B DATASET v1.0 Category: Text Summarizer ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SENTENCE_LENGTH 1000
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

void add_sentence(Document* doc, char* sentence) {
    if (doc->num_sentences >= MAX_SENTENCES) {
        printf("Error: Document has reached maximum number of sentences.\n");
        return;
    }

    int length = strlen(sentence);
    if (length > MAX_SENTENCE_LENGTH) {
        printf("Error: Sentence is too long.\n");
        return;
    }

    strcpy(doc->sentences[doc->num_sentences].text, sentence);
    doc->sentences[doc->num_sentences].length = length;
    doc->num_sentences++;
}

void summarize(Document* doc, char* summary) {
    int total_length = 0;
    for (int i = 0; i < doc->num_sentences; i++) {
        total_length += doc->sentences[i].length;
    }

    int summary_index = 0;
    int sentence_index = 0;
    while (summary_index < SUMMARY_LENGTH && sentence_index < doc->num_sentences) {
        if (total_length - doc->sentences[sentence_index].length < SUMMARY_LENGTH) {
            strcat(summary, doc->sentences[sentence_index].text);
            summary_index += doc->sentences[sentence_index].length;
        } else {
            int truncated_length = SUMMARY_LENGTH - total_length + doc->sentences[sentence_index].length;
            strncat(summary, doc->sentences[sentence_index].text, truncated_length);
            summary_index += truncated_length;
        }

        total_length -= doc->sentences[sentence_index].length;
        sentence_index++;
    }

    summary[SUMMARY_LENGTH - 1] = '\0';
}

int main() {
    Document doc;
    doc.num_sentences = 0;

    char sentence[MAX_SENTENCE_LENGTH];
    printf("Enter sentences (type 'done' when finished):\n");
    while (fgets(sentence, MAX_SENTENCE_LENGTH, stdin)) {
        if (strcmp(sentence, "done") == 0) {
            break;
        }

        add_sentence(&doc, sentence);
    }

    char summary[SUMMARY_LENGTH];
    summarize(&doc, summary);

    printf("Summary:\n%s\n", summary);

    return 0;
}