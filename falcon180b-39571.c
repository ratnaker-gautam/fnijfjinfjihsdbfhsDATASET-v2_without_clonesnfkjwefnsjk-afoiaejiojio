//Falcon-180B DATASET v1.0 Category: Text Summarizer ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SENTENCE_LENGTH 100
#define MAX_SENTENCES 1000
#define MAX_WORDS 10000

typedef struct {
    char sentence[MAX_SENTENCE_LENGTH];
    int length;
} Sentence;

typedef struct {
    Sentence sentences[MAX_SENTENCES];
    int num_sentences;
} Document;

void add_sentence(Document* doc, char* sentence) {
    if (doc->num_sentences >= MAX_SENTENCES) {
        printf("Error: Maximum number of sentences reached.\n");
        return;
    }

    strcpy(doc->sentences[doc->num_sentences].sentence, sentence);
    doc->sentences[doc->num_sentences].length = strlen(sentence);
    doc->num_sentences++;
}

void summarize(Document* doc, int num_words) {
    int total_words = 0;
    int num_sentences_added = 0;
    Sentence* last_sentence = NULL;

    for (int i = 0; i < doc->num_sentences; i++) {
        Sentence* sentence = &doc->sentences[i];

        if (total_words + sentence->length > num_words) {
            break;
        }

        total_words += sentence->length;
        num_sentences_added++;

        if (last_sentence!= NULL) {
            strcat(last_sentence->sentence, " ");
            strcat(last_sentence->sentence, sentence->sentence);
        } else {
            strcpy(last_sentence->sentence, sentence->sentence);
        }

        last_sentence = sentence;
    }

    if (num_sentences_added == 0) {
        printf("No sentences added to summary.\n");
    }
}

int main() {
    Document doc;
    doc.num_sentences = 0;

    char sentence[MAX_SENTENCE_LENGTH];
    while (fgets(sentence, MAX_SENTENCE_LENGTH, stdin)!= NULL) {
        add_sentence(&doc, sentence);
    }

    int num_words;
    printf("Enter the number of words for the summary: ");
    scanf("%d", &num_words);

    summarize(&doc, num_words);

    for (int i = 0; i < doc.num_sentences; i++) {
        printf("%s\n", doc.sentences[i].sentence);
    }

    return 0;
}