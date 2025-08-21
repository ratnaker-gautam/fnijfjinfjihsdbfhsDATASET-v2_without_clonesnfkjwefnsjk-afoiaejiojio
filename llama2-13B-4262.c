//LLAMA2-13B DATASET v1.0 Category: Log analysis ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>

#define MAX_LENGTH 1024
#define MAX_WORDS 10

typedef struct {
    char word[MAX_LENGTH];
    int frequency;
} word_t;

typedef struct {
    word_t words[MAX_WORDS];
    int total_frequency;
} document_t;

void init_document(document_t *doc) {
    int i;
    for (i = 0; i < MAX_WORDS; i++) {
        doc->words[i].frequency = 0;
    }
    doc->total_frequency = 0;
}

void add_word(document_t *doc, char *word) {
    int i;
    for (i = 0; i < MAX_WORDS; i++) {
        if (strcmp(doc->words[i].word, word) == 0) {
            doc->words[i].frequency++;
            break;
        }
    }
    if (i == MAX_WORDS) {
        printf("Word %s not found in the document\n", word);
    }
    doc->total_frequency++;
}

void print_document(document_t *doc) {
    int i;
    for (i = 0; i < MAX_WORDS; i++) {
        printf("%d. %s (%d times)\n", i + 1, doc->words[i].word, doc->words[i].frequency);
    }
    printf("Total frequency: %d\n", doc->total_frequency);
}

int main() {
    document_t doc;
    char *words[] = {"the", "quick", "brown", "fox", "jumps", "over", "lazy", "dog"};
    int i;

    init_document(&doc);

    for (i = 0; i < sizeof(words) / sizeof(words[0]); i++) {
        add_word(&doc, words[i]);
    }

    print_document(&doc);

    return 0;
}