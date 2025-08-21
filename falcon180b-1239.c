//Falcon-180B DATASET v1.0 Category: Text Summarizer ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SENTENCE_LENGTH 100
#define MAX_SENTENCES 1000
#define MAX_WORDS_IN_SUMMARY 50

typedef struct {
    char text[MAX_SENTENCE_LENGTH];
    int length;
} Sentence;

typedef struct {
    int num_sentences;
    Sentence sentences[MAX_SENTENCES];
} Document;

void add_sentence(Document *doc, char *sentence) {
    int i;
    for (i = 0; i < doc->num_sentences; i++) {
        if (doc->sentences[i].length == 0) {
            strcpy(doc->sentences[i].text, sentence);
            doc->sentences[i].length = strlen(sentence);
            return;
        }
    }
    printf("Error: Maximum number of sentences reached.\n");
    exit(1);
}

void print_document(Document *doc) {
    int i;
    for (i = 0; i < doc->num_sentences; i++) {
        printf("%s\n", doc->sentences[i].text);
    }
}

void generate_summary(Document *doc, char *summary, int max_words) {
    int i, j, k;
    int num_words = 0;
    char *words[MAX_WORDS_IN_SUMMARY];

    for (i = 0; i < doc->num_sentences; i++) {
        char *sentence = doc->sentences[i].text;
        int sentence_length = doc->sentences[i].length;

        char *token = strtok(sentence, " ");
        while (token!= NULL) {
            int word_length = strlen(token);
            if (num_words >= max_words) {
                break;
            }
            strcpy(words[num_words], token);
            num_words++;
            token = strtok(NULL, " ");
        }
    }

    for (i = 0; i < num_words; i++) {
        strcat(summary, words[i]);
        strcat(summary, " ");
    }
    summary[strlen(summary) - 1] = '\0';
}

int main() {
    Document doc;
    doc.num_sentences = 0;

    char sentence[MAX_SENTENCE_LENGTH];
    while (fgets(sentence, MAX_SENTENCE_LENGTH, stdin)!= NULL) {
        add_sentence(&doc, sentence);
    }

    char summary[MAX_SENTENCE_LENGTH];
    generate_summary(&doc, summary, MAX_WORDS_IN_SUMMARY);

    printf("Summary:\n%s\n", summary);

    return 0;
}