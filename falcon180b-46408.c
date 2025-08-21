//Falcon-180B DATASET v1.0 Category: Text Summarizer ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SENTENCE_LEN 1024
#define MAX_SENTENCES 1000
#define SUMMARY_LEN 256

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

    int len = strlen(sentence);
    if (len >= MAX_SENTENCE_LEN) {
        printf("Error: Sentence too long.\n");
        return;
    }

    strcpy(doc->sentences[doc->num_sentences].text, sentence);
    doc->sentences[doc->num_sentences].length = len;
    doc->num_sentences++;
}

int compare_sentences(const void* a, const void* b) {
    const Sentence* sa = (const Sentence*)a;
    const Sentence* sb = (const Sentence*)b;

    return strcmp(sa->text, sb->text);
}

void generate_summary(Document* doc, char* summary) {
    qsort(doc->sentences, doc->num_sentences, sizeof(Sentence), compare_sentences);

    int summary_len = 0;
    int i = 0;
    for (i = 0; i < doc->num_sentences && summary_len < SUMMARY_LEN; i++) {
        strncat(summary, doc->sentences[i].text, SUMMARY_LEN - summary_len);
        summary_len += doc->sentences[i].length;
    }

    summary[SUMMARY_LEN - 1] = '\0';
}

int main() {
    Document doc;
    doc.num_sentences = 0;

    char input[MAX_SENTENCE_LEN];
    while (fgets(input, MAX_SENTENCE_LEN, stdin)!= NULL) {
        add_sentence(&doc, input);
    }

    char summary[SUMMARY_LEN];
    generate_summary(&doc, summary);

    printf("Summary:\n%s\n", summary);

    return 0;
}