//Falcon-180B DATASET v1.0 Category: Text Summarizer ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SENTENCE_LENGTH 100
#define MAX_SENTENCES 1000

typedef struct {
    char text[MAX_SENTENCE_LENGTH];
    int length;
} Sentence;

typedef struct {
    Sentence sentences[MAX_SENTENCES];
    int num_sentences;
} Text;

void add_sentence(Text* text, char* sentence) {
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

void print_sentence(Sentence sentence) {
    printf("%s\n", sentence.text);
}

void print_text(Text text) {
    for (int i = 0; i < text.num_sentences; i++) {
        print_sentence(text.sentences[i]);
    }
}

int main() {
    Text text = {0};

    char input[MAX_SENTENCE_LENGTH];
    while (fgets(input, MAX_SENTENCE_LENGTH, stdin)!= NULL) {
        add_sentence(&text, input);
    }

    print_text(text);

    return 0;
}