//Falcon-180B DATASET v1.0 Category: Procedural Space Adventure ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_WORDS 100
#define MAX_SENTENCE_LENGTH 50
#define MAX_SENTENCES 10
#define MAX_PARAGRAPHS 5

typedef struct {
    char *words[MAX_WORDS];
    int num_words;
    char *sentences[MAX_SENTENCES];
    int num_sentences;
    char *paragraphs[MAX_PARAGRAPHS];
    int num_paragraphs;
} Text;

void generate_random_text(Text *text) {
    const char *words[] = {"the", "quick", "brown", "fox", "jumps", "over", "the", "lazy", "dog"};
    const int num_words = sizeof(words) / sizeof(words[0]);

    for (int i = 0; i < num_words; i++) {
        text->words[i] = strdup(words[i]);
    }
    text->num_words = num_words;

    const char *sentences[] = {"The quick brown fox jumps over the lazy dog.", "The lazy dog jumps over the quick brown fox."};
    const int num_sentences = sizeof(sentences) / sizeof(sentences[0]);

    for (int i = 0; i < num_sentences; i++) {
        text->sentences[i] = strdup(sentences[i]);
    }
    text->num_sentences = num_sentences;

    const char *paragraphs[] = {"The quick brown fox is a fast and agile animal.", "The lazy dog is known for its calm demeanor."};
    const int num_paragraphs = sizeof(paragraphs) / sizeof(paragraphs[0]);

    for (int i = 0; i < num_paragraphs; i++) {
        text->paragraphs[i] = strdup(paragraphs[i]);
    }
    text->num_paragraphs = num_paragraphs;
}

void print_random_text(Text *text) {
    for (int i = 0; i < text->num_sentences; i++) {
        printf("%s\n", text->sentences[i]);
    }
}

int main() {
    srand(time(NULL));

    Text text;
    generate_random_text(&text);
    print_random_text(&text);

    return 0;
}