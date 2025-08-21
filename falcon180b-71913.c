//Falcon-180B DATASET v1.0 Category: Text Summarizer ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SENTENCE_LENGTH 1000
#define MAX_SENTENCES 1000
#define MIN_SENTENCE_LENGTH 10

typedef struct {
    char* text;
    int length;
} Sentence;

void add_sentence(Sentence* sentences, int num_sentences, char* text) {
    if (num_sentences >= MAX_SENTENCES) {
        printf("Error: Maximum number of sentences reached.\n");
        return;
    }

    int sentence_length = strlen(text);
    if (sentence_length < MIN_SENTENCE_LENGTH) {
        printf("Error: Sentence is too short.\n");
        return;
    }

    sentences[num_sentences].text = malloc(sentence_length + 1);
    if (sentences[num_sentences].text == NULL) {
        printf("Error: Out of memory.\n");
        return;
    }

    strcpy(sentences[num_sentences].text, text);
    sentences[num_sentences].length = sentence_length;

    num_sentences++;
}

void print_sentences(Sentence* sentences, int num_sentences) {
    for (int i = 0; i < num_sentences; i++) {
        printf("%s\n", sentences[i].text);
    }
}

int main() {
    FILE* file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error: Could not open file.\n");
        return 1;
    }

    Sentence sentences[MAX_SENTENCES];
    int num_sentences = 0;

    char buffer[MAX_SENTENCE_LENGTH];
    while (fgets(buffer, MAX_SENTENCE_LENGTH, file)!= NULL) {
        char* token = strtok(buffer, " \t\r\n,.?!;:");
        while (token!= NULL) {
            add_sentence(sentences, num_sentences, token);
            token = strtok(NULL, " \t\r\n,.?!;:");
        }
    }

    fclose(file);

    print_sentences(sentences, num_sentences);

    return 0;
}