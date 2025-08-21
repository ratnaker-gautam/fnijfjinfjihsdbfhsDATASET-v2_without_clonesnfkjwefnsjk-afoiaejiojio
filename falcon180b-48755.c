//Falcon-180B DATASET v1.0 Category: Text Summarizer ; Style: ephemeral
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

Sentence sentences[MAX_SENTENCES];
int num_sentences;

void add_sentence(char *text) {
    int i;
    for (i = 0; i < num_sentences; i++) {
        if (strcmp(sentences[i].text, text) == 0) {
            return;
        }
    }
    strcpy(sentences[num_sentences].text, text);
    sentences[num_sentences].length = strlen(text);
    num_sentences++;
}

void print_sentences() {
    int i;
    for (i = 0; i < num_sentences; i++) {
        printf("%s\n", sentences[i].text);
    }
}

int main() {
    FILE *file;
    char ch;
    int i = 0;
    char sentence[MAX_SENTENCE_LENGTH];

    file = fopen("input.txt", "r");

    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    while ((ch = fgetc(file))!= EOF) {
        if (ch == '.' || ch == '!' || ch == '?') {
            sentence[i] = '\0';
            add_sentence(sentence);
            i = 0;
        } else if (isspace(ch)) {
            sentence[i] = '\0';
            add_sentence(sentence);
            i = 0;
        } else {
            sentence[i++] = ch;
        }
    }

    if (i > 0) {
        sentence[i] = '\0';
        add_sentence(sentence);
    }

    fclose(file);

    print_sentences();

    return 0;
}