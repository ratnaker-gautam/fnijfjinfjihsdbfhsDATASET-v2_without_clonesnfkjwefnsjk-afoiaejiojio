//Falcon-180B DATASET v1.0 Category: Text Summarizer ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SENTENCE_LENGTH 1000
#define MAX_SENTENCES 1000
#define MIN_SENTENCE_LENGTH 10

typedef struct {
    char text[MAX_SENTENCE_LENGTH];
    int length;
} Sentence;

typedef struct {
    Sentence sentences[MAX_SENTENCES];
    int num_sentences;
} Text;

void init_sentence(Sentence *sentence) {
    sentence->length = 0;
    sentence->text[0] = '\0';
}

void add_word(Sentence *sentence, char *word) {
    int len = strlen(word);
    if (sentence->length + len + 1 > MAX_SENTENCE_LENGTH) {
        return;
    }

    strcat(sentence->text, word);
    sentence->length += len;

    if (sentence->length >= MIN_SENTENCE_LENGTH) {
        sentence->text[sentence->length - 1] = '.';
        sentence->length--;
    }
}

void init_text(Text *text) {
    text->num_sentences = 0;
}

void add_sentence(Text *text, Sentence *sentence) {
    text->sentences[text->num_sentences++] = *sentence;
}

void print_sentence(Sentence *sentence) {
    printf("%s\n", sentence->text);
}

void print_text(Text *text) {
    for (int i = 0; i < text->num_sentences; i++) {
        print_sentence(&text->sentences[i]);
    }
}

int main() {
    Text text;
    init_text(&text);

    char input[MAX_SENTENCE_LENGTH];
    while (fgets(input, MAX_SENTENCE_LENGTH, stdin)!= NULL) {
        char *word = strtok(input, ",.?!;:");
        while (word!= NULL) {
            if (strlen(word) >= MIN_SENTENCE_LENGTH) {
                Sentence sentence;
                init_sentence(&sentence);
                add_word(&sentence, word);
                add_sentence(&text, &sentence);
            }
            word = strtok(NULL, ",.?!;:");
        }
    }

    print_text(&text);

    return 0;
}