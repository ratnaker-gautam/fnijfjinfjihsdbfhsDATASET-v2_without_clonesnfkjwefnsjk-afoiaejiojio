//Falcon-180B DATASET v1.0 Category: Text Summarizer ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SENTENCE_LENGTH 1000
#define MAX_SENTENCES 1000
#define MAX_WORDS 10000
#define SENTENCE_END '.'
#define SENTENCE_START''

typedef struct {
    char text[MAX_SENTENCE_LENGTH];
    int length;
} Sentence;

typedef struct {
    Sentence sentences[MAX_SENTENCES];
    int num_sentences;
} Text;

void add_sentence(Text* text, const char* sentence) {
    if (text->num_sentences >= MAX_SENTENCES) {
        printf("Error: Maximum number of sentences reached.\n");
        return;
    }

    int length = strlen(sentence);
    if (length >= MAX_SENTENCE_LENGTH) {
        printf("Error: Sentence is too long.\n");
        return;
    }

    strcpy(text->sentences[text->num_sentences].text, sentence);
    text->sentences[text->num_sentences].length = length;
    text->num_sentences++;
}

void summarize(Text* text, int num_words) {
    if (text->num_sentences == 0) {
        printf("No sentences found.\n");
        return;
    }

    int total_words = 0;
    for (int i = 0; i < text->num_sentences; i++) {
        total_words += text->sentences[i].length;
    }

    if (total_words <= num_words) {
        printf("Summary: %s\n", text->sentences[0].text);
        return;
    }

    int current_sentence = 0;
    while (total_words > num_words) {
        total_words -= text->sentences[current_sentence].length;
        current_sentence++;
    }

    printf("Summary: ");
    for (int i = current_sentence; i < text->num_sentences; i++) {
        printf("%s ", text->sentences[i].text);
    }
    printf("\n");
}

int main() {
    Text text;
    memset(&text, 0, sizeof(text));

    char input[MAX_SENTENCE_LENGTH];
    while (fgets(input, MAX_SENTENCE_LENGTH, stdin)!= NULL) {
        if (input[0] == SENTENCE_END) {
            add_sentence(&text, input);
        }
    }

    int num_words;
    printf("Enter the number of words you want in the summary: ");
    scanf("%d", &num_words);

    summarize(&text, num_words);

    return 0;
}